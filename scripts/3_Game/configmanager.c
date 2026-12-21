const protected static string m_SSProfileDIR = "$profile:";
const protected static string m_SSConfigDIR = "BasicSpawnSelect";
const protected static string m_SSConfigPath = m_SSProfileDIR + m_SSConfigDIR + "/" + "server-config.json";

class SpawnSelectConfig
{
    int                                 SpawnSystemMode;
    autoptr array<autoptr SpawnLocationObject>  SpawnLocations;
    autoptr array<autoptr SpawnTicketObject>    SpawnTickets;

    void SpawnSelectConfig()
    {
        SpawnLocations = new array<autoptr SpawnLocationObject>();
        SpawnTickets = new array<autoptr SpawnTicketObject>();
    }

    void DefaultSettings()
    {
        SpawnSystemMode = 1;
        SpawnLocations.Insert(new ref SpawnLocationObject("Kamenka", Vector(1892.109985,6.171125,2244.129883), 500));
        SpawnLocations.Insert(new ref SpawnLocationObject("West Balota", Vector(4025.159912,6.494447,2620.459961), 1000));
        SpawnLocations.Insert(new ref SpawnLocationObject("Chernogorsk", Vector(6387.430176,9.290138,2699.479980), 1000));
        SpawnLocations.Insert(new ref SpawnLocationObject("Elektrozavodsk", Vector(10322.400391,5.811278,2171.159912), 1000));
        SpawnTickets.Insert(new ref SpawnTicketObject("BasicSpawnSelect_SpawnTicket", "Bandit", Vector(4111.30, 0, 8912.79), 50, SpawnLocations, "1 2 3 4 5 6 7 8", "8 10-10:15 11:20-12 12:30-12:45 13-14"));
        SpawnTickets.Insert(new ref SpawnTicketObject("BasicSpawnSelect_SpawnTicket", "Admin",  Vector(4111.30, 0, 8912.79), 50, SpawnLocations, "", ""));

        SaveSpawnConfig();
    }

    void SaveSpawnConfig()
    {
        if (!FileExist(m_SSProfileDIR + m_SSConfigDIR + "/"))
			MakeDirectory(m_SSProfileDIR + m_SSConfigDIR + "/");

        JsonFileLoader<SpawnSelectConfig>.JsonSaveFile(m_SSConfigPath, this);
    }

    void UpdateTickets(string Classname, string Id, vector UsePosition, float UseRadius, ref array<ref SpawnLocationObject> Spawn, string UseDays, string UseHours)
    {
        SpawnTickets.Insert(new ref SpawnTicketObject(Classname, Id, UsePosition, UseRadius, Spawn, UseDays, UseHours));
        JsonFileLoader<SpawnSelectConfig>.JsonSaveFile(m_SSConfigPath, this);
    }

    void UpdateLocations(string SpawnLocationName, vector SpawnLocation, float RandomRadius)
    {
        if(!SpawnLocationName || !SpawnLocation || !RandomRadius) return;
        SpawnLocations.Insert(new autoptr SpawnLocationObject(SpawnLocationName, SpawnLocation, RandomRadius));
        JsonFileLoader<SpawnSelectConfig>.JsonSaveFile(m_SSConfigPath, this);
    }

    void DeleteLocation(string SpawnLocationName, vector SpawnLocation, float RandomRadius)
    {
        for(int i = 0; i < SpawnLocations.Count(); i++)
        {
            if(SpawnLocations.Get(i).GetName() == SpawnLocationName && SpawnLocations.Get(i).GetExactSpot() == SpawnLocation && SpawnLocations.Get(i).GetExactRadius() == RandomRadius)
            {
                SpawnLocations.Remove(i);
            }
            JsonFileLoader<SpawnSelectConfig>.JsonSaveFile(m_SSConfigPath, this);
        }
    }

    static autoptr SpawnSelectConfig LoadConfig()
    {
        autoptr SpawnSelectConfig settings = new SpawnSelectConfig;
        if(!FileExist(m_SSConfigDIR))
            MakeDirectory(m_SSConfigDIR);
        if(FileExist(m_SSConfigPath))
        {
            LogLine("Found server-config loading existing config...");
            JsonFileLoader<SpawnSelectConfig>.JsonLoadFile(m_SSConfigPath, settings);
        }
        else
        {
            LogLine("No server-config found try to write default config...");
            settings.DefaultSettings();
        }
        return settings;
    }
};

/* Global Getter for config */
static autoptr SpawnSelectConfig g_SpawnSelectConfig;
static autoptr SpawnSelectConfig GetBasicSpawnSelectServerConfig(bool foreceReload) 
{

    if (g_Game.IsServer() && !g_SpawnSelectConfig && !foreceReload) 
    {
        g_SpawnSelectConfig = SpawnSelectConfig.LoadConfig();
    }
    else if(foreceReload)
    {
        g_SpawnSelectConfig = SpawnSelectConfig.LoadConfig();
    }
    return g_SpawnSelectConfig;
};
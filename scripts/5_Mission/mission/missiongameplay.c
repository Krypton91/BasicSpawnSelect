modded class MissionGameplay extends MissionBase 
{
    override void OnKeyRelease(int key)
	{
        super.OnKeyRelease(key);
        
        if(key == KeyCode.KC_ESCAPE && GetSpawnSelectClient() && GetSpawnSelectClient().IsLocalPlayerAdmin())
        {
            GetSpawnSelectClient().CloseSpawnMenu();
        }
    }

    override void OnUpdate(float timeslice) 
    {
        super.OnUpdate(timeslice);
        if (GetUApi() && !m_UIManager.IsMenuOpen(MENU_CHAT_INPUT))
        {
            Input input = GetGame().GetInput();
            if (input && input.LocalPress("UABasicSpawnSelection", false) && GetSpawnSelectClient() && GetSpawnSelectClient().IsLocalPlayerAdmin())
            {
                GetSpawnSelectClient().OpenSpawnMenu();
            }
        }
    }
}
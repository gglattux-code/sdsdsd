#include <a_samp>
#include <ElectHUD>

main() {}

public OnGameModeInit()
{
    SetGameModeText("Elect Roleplay | HUD Demo");
    AddPlayerClass(0, 1958.3783, 1343.1572, 15.3746, 269.1425, 0, 0, 0, 0, 0, 0);
    ShowNameTags(1);
    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    UsePlayerPedAnims();
    return 1;
}

public OnPlayerConnect(playerid)
{
    ElectHUD_OnPlayerConnect(playerid);
    return 1;
}

public OnPlayerSpawn(playerid)
{
    ElectHUD_OnPlayerSpawn(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    ElectHUD_OnPlayerDisconnect(playerid);
    return 1;
}

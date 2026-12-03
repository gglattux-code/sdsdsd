#if defined _ELECTHUD_CEF_INCLUDED
    #endinput
#endif
#define _ELECTHUD_CEF_INCLUDED

#include <cef>

#if !defined ELECT_HUD_CEF_URL
    #define ELECT_HUD_CEF_URL "ElectHUD/index.html"
#endif

#if !defined ELECT_HUD_CEF_BROWSER_ID
    #define ELECT_HUD_CEF_BROWSER_ID (19001)
#endif

new bool:gElectHudCEFInitialized[MAX_PLAYERS];
new bool:gElectHudCEFReady[MAX_PLAYERS];
new bool:gElectHudCEFSpawned[MAX_PLAYERS];
new gElectHudCEFTimer[MAX_PLAYERS];

stock ElectHUD_OnPlayerConnect(playerid)
{
    if (gElectHudCEFTimer[playerid] != 0)
    {
        KillTimer(gElectHudCEFTimer[playerid]);
        gElectHudCEFTimer[playerid] = 0;
    }

    gElectHudCEFInitialized[playerid] = false;
    gElectHudCEFReady[playerid] = false;
    gElectHudCEFSpawned[playerid] = false;
    return 1;
}

stock ElectHUD_OnPlayerSpawn(playerid)
{
    gElectHudCEFSpawned[playerid] = true;

    if (gElectHudCEFReady[playerid])
    {
        cef_hide_browser(playerid, ELECT_HUD_CEF_BROWSER_ID, false);
        ElectHUD_Update(playerid);
    }
    return 1;
}

stock ElectHUD_OnPlayerDeath(playerid)
{
    gElectHudCEFSpawned[playerid] = false;

    if (gElectHudCEFReady[playerid])
    {
        cef_hide_browser(playerid, ELECT_HUD_CEF_BROWSER_ID, true);
    }
    return 1;
}

stock ElectHUD_OnPlayerDisconnect(playerid)
{
    if (gElectHudCEFTimer[playerid] != 0)
    {
        KillTimer(gElectHudCEFTimer[playerid]);
        gElectHudCEFTimer[playerid] = 0;
    }

    gElectHudCEFInitialized[playerid] = false;
    gElectHudCEFReady[playerid] = false;
    gElectHudCEFSpawned[playerid] = false;
    return 1;
}

stock ElectHUD_OnCefInitialize(playerid, success)
{
    if (!IsPlayerConnected(playerid)) return 0;

    if (!success)
    {
        printf("[ElectHUD-CEF] CEF client is not available for player %d", playerid);
        return 0;
    }

    if (gElectHudCEFInitialized[playerid]) return 1;

    gElectHudCEFInitialized[playerid] = true;
    cef_create_browser(playerid, ELECT_HUD_CEF_BROWSER_ID, ELECT_HUD_CEF_URL, true, false);
    return 1;
}

stock ElectHUD_OnCefBrowserCreated(playerid, browserid, status_code)
{
    if (browserid != ELECT_HUD_CEF_BROWSER_ID) return 1;

    if (status_code != 200)
    {
        printf("[ElectHUD-CEF] Local HUD failed for player %d. Browser status: %d", playerid, status_code);
        return 0;
    }

    gElectHudCEFReady[playerid] = true;
    cef_hide_browser(playerid, ELECT_HUD_CEF_BROWSER_ID, !gElectHudCEFSpawned[playerid]);

    if (gElectHudCEFTimer[playerid] != 0)
    {
        KillTimer(gElectHudCEFTimer[playerid]);
    }

    gElectHudCEFTimer[playerid] = SetTimerEx("ElectHUD_CEF_Refresh", 1000, true, "i", playerid);
    ElectHUD_Update(playerid);
    return 1;
}

stock ElectHUD_Update(playerid)
{
    if (!IsPlayerConnected(playerid)) return 0;
    if (!gElectHudCEFReady[playerid]) return 0;

    new playerName[MAX_PLAYER_NAME];
    new Float:health;
    new Float:armour;
    new healthPercent;
    new armourPercent;
    new money;

    GetPlayerName(playerid, playerName, sizeof(playerName));
    GetPlayerHealth(playerid, health);
    GetPlayerArmour(playerid, armour);

    if (health < 0.0) health = 0.0;
    if (health > 100.0) health = 100.0;
    if (armour < 0.0) armour = 0.0;
    if (armour > 100.0) armour = 100.0;

    healthPercent = floatround(health, floatround_round);
    armourPercent = floatround(armour, floatround_round);
    money = GetPlayerMoney(playerid);

    cef_emit_event(
        playerid,
        "electhud:update",
        CEFSTR(playerName),
        CEFINT(playerid),
        CEFINT(healthPercent),
        CEFINT(armourPercent),
        CEFINT(money)
    );
    return 1;
}

forward ElectHUD_CEF_Refresh(playerid);
public ElectHUD_CEF_Refresh(playerid)
{
    if (!IsPlayerConnected(playerid)) return 0;
    if (!gElectHudCEFReady[playerid]) return 0;
    ElectHUD_Update(playerid);
    return 1;
}

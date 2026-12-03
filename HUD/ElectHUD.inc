#if defined _ELECT_HUD_INCLUDED
    #endinput
#endif
#define _ELECT_HUD_INCLUDED

#if !defined ELECT_HUD_TITLE
    #define ELECT_HUD_TITLE "ELECT ROLEPLAY"
#endif

#if !defined ELECT_HUD_SERVER
    #define ELECT_HUD_SERVER "SERVER 01"
#endif

#define EH_PANEL             (0)
#define EH_ACCENT            (1)
#define EH_HEADER            (2)
#define EH_SERVER            (3)
#define EH_PLAYER_LABEL      (4)
#define EH_NICK              (5)
#define EH_ID                (6)
#define EH_DIVIDER           (7)
#define EH_HP_LABEL          (8)
#define EH_HP_BACK           (9)
#define EH_HP_FILL           (10)
#define EH_HP_VALUE          (11)
#define EH_ARMOR_LABEL       (12)
#define EH_ARMOR_BACK        (13)
#define EH_ARMOR_FILL        (14)
#define EH_ARMOR_VALUE       (15)
#define EH_MONEY             (16)
#define EH_COUNT             (17)

#define EH_COLOR_PANEL       0x101722E8
#define EH_COLOR_ACCENT      0xD6A34DFF
#define EH_COLOR_WHITE       0xF2F4F7FF
#define EH_COLOR_MUTED       0x9AA6B5FF
#define EH_COLOR_TRACK       0x354151FF
#define EH_COLOR_HEALTH      0x62C98BFF
#define EH_COLOR_ARMOR       0x6EA8FEFF

new PlayerText:gElectHudTD[MAX_PLAYERS][EH_COUNT];
new bool:gElectHudCreated[MAX_PLAYERS];
new gElectHudTimer[MAX_PLAYERS];

stock PlayerText:ElectHUD_CreateText(playerid, Float:x, Float:y, const text[], color, Float:letterX, Float:letterY, font = 1, alignment = 1)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, td, font);
    PlayerTextDrawLetterSize(playerid, td, letterX, letterY);
    PlayerTextDrawAlignment(playerid, td, alignment);
    PlayerTextDrawColor(playerid, td, color);
    PlayerTextDrawBackgroundColor(playerid, td, 0x00000000);
    PlayerTextDrawSetShadow(playerid, td, 0);
    PlayerTextDrawSetOutline(playerid, td, 0);
    PlayerTextDrawSetProportional(playerid, td, 1);
    PlayerTextDrawSetSelectable(playerid, td, 0);
    return td;
}

stock PlayerText:ElectHUD_CreateBox(playerid, Float:x, Float:y, Float:width, Float:height, color)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, td, 1);
    PlayerTextDrawLetterSize(playerid, td, 0.0, height);
    PlayerTextDrawTextSize(playerid, td, x + width - 5.0, 0.0);
    PlayerTextDrawUseBox(playerid, td, 1);
    PlayerTextDrawBoxColor(playerid, td, color);
    PlayerTextDrawColor(playerid, td, 0xFFFFFFFF);
    PlayerTextDrawSetShadow(playerid, td, 0);
    PlayerTextDrawSetOutline(playerid, td, 0);
    PlayerTextDrawSetProportional(playerid, td, 1);
    PlayerTextDrawSetSelectable(playerid, td, 0);
    return td;
}

stock ElectHUD_Create(playerid)
{
    if (!IsPlayerConnected(playerid)) return 0;
    if (gElectHudCreated[playerid]) ElectHUD_Destroy(playerid);

    gElectHudTD[playerid][EH_PANEL] = ElectHUD_CreateBox(playerid, 478.0, 20.0, 148.0, 10.8, EH_COLOR_PANEL);
    gElectHudTD[playerid][EH_ACCENT] = ElectHUD_CreateBox(playerid, 478.0, 20.0, 2.8, 10.8, EH_COLOR_ACCENT);

    gElectHudTD[playerid][EH_HEADER] = ElectHUD_CreateText(playerid, 486.0, 24.0, ELECT_HUD_TITLE, EH_COLOR_WHITE, 0.19, 0.95, 1);
    gElectHudTD[playerid][EH_SERVER] = ElectHUD_CreateText(playerid, 622.0, 24.0, ELECT_HUD_SERVER, EH_COLOR_ACCENT, 0.14, 0.80, 1, 3);

    gElectHudTD[playerid][EH_PLAYER_LABEL] = ElectHUD_CreateText(playerid, 486.0, 43.0, "PLAYER", EH_COLOR_MUTED, 0.13, 0.75, 1);
    gElectHudTD[playerid][EH_NICK] = ElectHUD_CreateText(playerid, 486.0, 54.0, "Player", EH_COLOR_WHITE, 0.22, 1.05, 1);
    gElectHudTD[playerid][EH_ID] = ElectHUD_CreateText(playerid, 622.0, 57.0, "ID 0", EH_COLOR_MUTED, 0.14, 0.80, 1, 3);

    gElectHudTD[playerid][EH_DIVIDER] = ElectHUD_CreateBox(playerid, 486.0, 72.0, 132.0, 0.08, 0x465366AA);

    gElectHudTD[playerid][EH_HP_LABEL] = ElectHUD_CreateText(playerid, 486.0, 78.0, "HP", EH_COLOR_MUTED, 0.14, 0.80, 1);
    gElectHudTD[playerid][EH_HP_BACK] = ElectHUD_CreateBox(playerid, 510.0, 80.5, 88.0, 0.42, EH_COLOR_TRACK);
    gElectHudTD[playerid][EH_HP_FILL] = ElectHUD_CreateBox(playerid, 510.0, 80.5, 88.0, 0.42, EH_COLOR_HEALTH);
    gElectHudTD[playerid][EH_HP_VALUE] = ElectHUD_CreateText(playerid, 622.0, 77.0, "100%", EH_COLOR_WHITE, 0.14, 0.80, 1, 3);

    gElectHudTD[playerid][EH_ARMOR_LABEL] = ElectHUD_CreateText(playerid, 486.0, 92.0, "ARMOR", EH_COLOR_MUTED, 0.14, 0.80, 1);
    gElectHudTD[playerid][EH_ARMOR_BACK] = ElectHUD_CreateBox(playerid, 510.0, 94.5, 88.0, 0.42, EH_COLOR_TRACK);
    gElectHudTD[playerid][EH_ARMOR_FILL] = ElectHUD_CreateBox(playerid, 510.0, 94.5, 88.0, 0.42, EH_COLOR_ARMOR);
    gElectHudTD[playerid][EH_ARMOR_VALUE] = ElectHUD_CreateText(playerid, 622.0, 91.0, "0%", EH_COLOR_WHITE, 0.14, 0.80, 1, 3);

    gElectHudTD[playerid][EH_MONEY] = ElectHUD_CreateText(playerid, 622.0, 108.0, "$0", EH_COLOR_ACCENT, 0.17, 0.90, 1, 3);

    gElectHudCreated[playerid] = true;

    for (new i = 0; i < EH_COUNT; i++)
    {
        PlayerTextDrawShow(playerid, gElectHudTD[playerid][i]);
    }

    if (gElectHudTimer[playerid]) KillTimer(gElectHudTimer[playerid]);
    gElectHudTimer[playerid] = SetTimerEx("ElectHUD_Refresh", 1000, true, "i", playerid);

    ElectHUD_Update(playerid);
    return 1;
}

stock ElectHUD_Update(playerid)
{
    if (!IsPlayerConnected(playerid) || !gElectHudCreated[playerid]) return 0;

    new playerName[MAX_PLAYER_NAME];
    new text[64];
    new Float:health;
    new Float:armor;
    new Float:healthWidth;
    new Float:armorWidth;
    new healthPercent;
    new armorPercent;
    new healthColor;

    GetPlayerName(playerid, playerName, sizeof(playerName));
    PlayerTextDrawSetString(playerid, gElectHudTD[playerid][EH_NICK], playerName);

    format(text, sizeof(text), "ID %d", playerid);
    PlayerTextDrawSetString(playerid, gElectHudTD[playerid][EH_ID], text);

    GetPlayerHealth(playerid, health);
    GetPlayerArmour(playerid, armor);

    if (health < 0.0) health = 0.0;
    if (health > 100.0) health = 100.0;
    if (armor < 0.0) armor = 0.0;
    if (armor > 100.0) armor = 100.0;

    healthPercent = floatround(health, floatround_round);
    armorPercent = floatround(armor, floatround_round);
    healthWidth = 88.0 * (health / 100.0);
    armorWidth = 88.0 * (armor / 100.0);

    PlayerTextDrawTextSize(playerid, gElectHudTD[playerid][EH_HP_FILL], 510.0 + healthWidth - 5.0, 0.0);
    PlayerTextDrawTextSize(playerid, gElectHudTD[playerid][EH_ARMOR_FILL], 510.0 + armorWidth - 5.0, 0.0);

    if (healthPercent > 60) healthColor = EH_COLOR_HEALTH;
    else if (healthPercent > 30) healthColor = 0xE7B85CFF;
    else healthColor = 0xE46B6BFF;

    PlayerTextDrawBoxColor(playerid, gElectHudTD[playerid][EH_HP_FILL], healthColor);

    format(text, sizeof(text), "%d%%", healthPercent);
    PlayerTextDrawSetString(playerid, gElectHudTD[playerid][EH_HP_VALUE], text);

    format(text, sizeof(text), "%d%%", armorPercent);
    PlayerTextDrawSetString(playerid, gElectHudTD[playerid][EH_ARMOR_VALUE], text);

    format(text, sizeof(text), "$%d", GetPlayerMoney(playerid));
    PlayerTextDrawSetString(playerid, gElectHudTD[playerid][EH_MONEY], text);

    return 1;
}

stock ElectHUD_Destroy(playerid)
{
    if (gElectHudTimer[playerid])
    {
        KillTimer(gElectHudTimer[playerid]);
        gElectHudTimer[playerid] = 0;
    }

    if (!gElectHudCreated[playerid]) return 1;

    for (new i = 0; i < EH_COUNT; i++)
    {
        PlayerTextDrawHide(playerid, gElectHudTD[playerid][i]);
        PlayerTextDrawDestroy(playerid, gElectHudTD[playerid][i]);
    }

    gElectHudCreated[playerid] = false;
    return 1;
}

stock ElectHUD_OnPlayerConnect(playerid)
{
    gElectHudCreated[playerid] = false;
    gElectHudTimer[playerid] = 0;
    return 1;
}

stock ElectHUD_OnPlayerSpawn(playerid)
{
    if (!gElectHudCreated[playerid]) return ElectHUD_Create(playerid);
    ElectHUD_Update(playerid);
    for (new i = 0; i < EH_COUNT; i++)
    {
        PlayerTextDrawShow(playerid, gElectHudTD[playerid][i]);
    }
    return 1;
}

stock ElectHUD_OnPlayerDisconnect(playerid)
{
    return ElectHUD_Destroy(playerid);
}

forward ElectHUD_Refresh(playerid);
public ElectHUD_Refresh(playerid)
{
    if (!IsPlayerConnected(playerid)) return 0;
    ElectHUD_Update(playerid);
    return 1;
}

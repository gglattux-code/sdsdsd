# ElectHUD для SA-MP 0.3.7

HUD использует стандартные PlayerTextDraw из a_samp. Дополнительные плагины и клиентские моды для этой версии не нужны.

## Установка в существующий мод

1. Скопируй ElectHUD.inc в папку pawno/include/.
2. В основном .pwn, сразу после #include <a_samp>, добавь строки:

    #define ELECT_HUD_TITLE "ELECT ROLEPLAY"
    #define ELECT_HUD_SERVER "SERVER 01"
    #include <ElectHUD>

3. В уже существующие колбэки добавь вызовы ElectHUD_OnPlayerConnect(playerid), ElectHUD_OnPlayerSpawn(playerid) и ElectHUD_OnPlayerDisconnect(playerid). Не создавай вторые колбэки с такими же именами. Если эти функции уже есть в моде, просто добавь соответствующий вызов внутрь имеющихся функций и сохрани их остальную логику.

4. Скомпилируй основной .pwn через Pawno. Полученный .amx положи в gamemodes/ и укажи его имя в параметре gamemode файла server.cfg.

## Проверка на чистой сборке

ElectHUD_Demo.pwn — отдельный тестовый режим. Положи ElectHUD.inc в pawno/include/, открой ElectHUD_Demo.pwn в Pawno и скомпилируй. Полученный AMX можно запустить на чистом сервере SA-MP 0.3.7.

## Карта

HUD не заменяет стандартный радар GTA:SA — он остаётся на клиенте в обычном месте. Изменить изображение радара или вывести собственную карту только серверным Pawn-кодом нельзя: для этого потребуются клиентские текстуры/моды или отдельный клиентский интерфейс.

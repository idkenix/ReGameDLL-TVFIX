# ReGameDLL CS — Teleport Velocity Fix (TVFIX)

[English](#english) · [Русский](#русский) · [Upstream documentation](README.upstream.md)

## English

An unofficial fork of [ReGameDLL_CS](https://github.com/s1lentq/ReGameDLL_CS), based on 5.26.0.668, for Counter-Strike 1.6 Speedrun, KZ and BunnyHop servers. It preserves player momentum through specially named teleports and compensates for stale client yaw commands after teleportation. This addresses severe braking at high `sv_airaccelerate` without changing that cvar globally.

### Mapping in JACK

![Teleport setup in JACK — schematic illustration](docs/jack_teleport_setup_en.png)

1. Create a brush covering the teleport entrance (use the `AAATRIGGER` texture).
2. Select the brush, press **Ctrl+T** and choose `trigger_teleport`.
3. Open its properties (**Alt+Enter**) and set:

   | Property | Key | Value |
   |---|---|---|
   | Name | `targetname` | `teleport_save_velocity` |
   | Target | `target` | `exit_01` |

4. With the Entity Tool, place an `info_teleport_destination` at the exit, with enough clearance for the player.
5. Set its properties:

   | Property | Key | Value |
   |---|---|---|
   | Name | `targetname` | `exit_01` |
   | Angle / Yaw | `angle` | `90` (example) |

6. Compile the map and test on a server running TVFIX. No special spawnflags or custom FGD are required. Leave optional teleport flags at their defaults.

Use a unique destination name for each exit (`exit_02`, etc.). Every TVFIX entrance uses the same name `teleport_save_velocity`. The old `Teleport_SaveSpeed` name is not supported by this patch. Unmarked teleports retain normal ReGameDLL behavior. Without this fork, the name alone does not preserve momentum.

### Server installation

Back up the existing game library, stop the server and replace `cstrike/dlls/mp.dll` (Windows x86) or `cstrike/dlls/cs.so` (Linux x86) with the corresponding build. Disable other teleport velocity fixes to avoid conflicts. Restart the server and check `game version` and the TVFIX cvars. This is a GameDLL replacement, not a Metamod or AMXX plugin. No custom client DLL is required.

### Configuration

The defaults are included in `dist/game.cfg`. Merge the TVFIX section into your existing `cstrike/game.cfg` (do not overwrite your custom settings):

```cfg
tvfix_mode 1
tvfix_angles 1
tvfix_angle_timeout 500
tvfix_debug 0
```

| Cvar | Description |
|---|---|
| `tvfix_mode` | `0`: disable; `1`: rotate XY velocity by the change in view yaw; `2`: redirect XY velocity along destination yaw. Both enabled modes preserve Z velocity at teleportation. |
| `tvfix_angles` | `1`: compensate for stale yaw commands; `0`: disable angle compensation. |
| `tvfix_angle_timeout` | Maximum correction window in milliseconds (default 500, clamped to 0–2000). Correction stops earlier when the received yaw is closer to the destination yaw. |
| `tvfix_debug` | `1`: one diagnostic message per marked teleport; `0`: off (default). |

Normal movement physics, acceleration and engine velocity limits remain in effect. The correction uses a yaw proximity heuristic, not an explicit client acknowledgment. Extreme latency, rapid mouse turns and repeated teleports should be tested before production deployment. The D3 algorithm was tested on Windows with ReHLDS 3.13.0.788-dev and `sv_airaccelerate 999999`; this cleaned-up release and Linux runtime have not yet been verified.

### Build

GitHub Actions → **Build TVFIX Windows and Linux x86** → **Run workflow**. Download `TVFIX-Win32` or `TVFIX-Linux32` from the successful run. See [build instructions](TVFIX_BUILD.md).

## Русский

Неофициальная модификация ReGameDLL_CS 5.26.0.668 для Speedrun, KZ и BunnyHop серверов CS 1.6. Сохраняет скорость при телепортации и компенсирует старые углы команд клиента после поворота камеры. Не требует изменения `sv_airaccelerate`.

### Настройка в JACK

![Схема настройки телепорта в JACK](docs/jack_teleport_setup_ru.png)

1. Создай браш входа в телепорт с текстурой `AAATRIGGER`.
2. Выдели его, нажми **Ctrl+T**, выбери `trigger_teleport`.
3. В свойствах (**Alt+Enter**) укажи:

   | Поле | Ключ | Значение |
   |---|---|---|
   | Name | `targetname` | `teleport_save_velocity` |
   | Target | `target` | `exit_01` |

4. Создай точечную энтити `info_teleport_destination` в месте выхода, оставив достаточно свободного пространства для игрока.
5. Укажи её свойства:

   | Поле | Ключ | Значение |
   |---|---|---|
   | Name | `targetname` | `exit_01` |
   | Angle / Yaw | `angle` | `90` (пример) |

6. Скомпилируй карту и проверь на сервере с TVFIX. Дополнительные флаги и специальный FGD не нужны. Оставь стандартные флаги телепорта.

Для каждого выхода используй уникальное имя (`exit_02`, `exit_03` и т. д.). Имя всех входов TVFIX одинаковое: `teleport_save_velocity`. Старое имя `Teleport_SaveSpeed` больше не поддерживается. Обычные телепорты работают по стандартным правилам ReGameDLL. На сервере без TVFIX одного имени недостаточно.

### Установка

Сохрани резервную копию оригинальной библиотеки, останови сервер и замени `cstrike/dlls/mp.dll` для Windows x86 или `cstrike/dlls/cs.so` для Linux x86. Отключи другие плагины сохранения скорости телепортов и запусти сервер. Это замена GameDLL, а не плагин AMXX/Metamod. Клиент менять не нужно.

### Квары

Настройки уже добавлены в `dist/game.cfg`. Перенеси блок TVFIX в свой `cstrike/game.cfg`, сохранив остальные настройки сервера.

| Квар | Описание |
|---|---|
| `tvfix_mode 1` | `0` — выключить; `1` — повернуть вектор XY на разницу углов обзора; `2` — направить XY строго по углу выхода. Вертикальная скорость сохраняется в обоих режимах. |
| `tvfix_angles 1` | Компенсация старых углов команд клиента. `0` — отключить. |
| `tvfix_angle_timeout 500` | Максимальное время коррекции в мс (0–2000). Завершается раньше, когда угол команды становится ближе к углу выхода. |
| `tvfix_debug 0` | `1` — одна строка на специальный телепорт; `0` — выключить. |

Физика движения и ограничения скорости движка сохраняются. Коррекция определяет синхронизацию по близости углов, а не по подтверждению клиента. При высоком пинге и резких движениях мышью необходимы дополнительные тесты. Алгоритм D3 проверялся на Windows с ReHLDS 3.13.0.788-dev и `sv_airaccelerate 999999`; финальная сборка и Linux пока не проверены.

### Сборка

В GitHub Actions выбери **Build TVFIX Windows and Linux x86** → **Run workflow**. После успешной сборки скачай `TVFIX-Win32` или `TVFIX-Linux32`. Подробнее: [TVFIX_BUILD.md](TVFIX_BUILD.md).

## Credits & license

Based on [ReGameDLL_CS](https://github.com/s1lentq/ReGameDLL_CS). This is an independent modification, not an official upstream release. Original credits and documentation are preserved in [README.upstream.md](README.upstream.md). Licensed under the original [GPL-3.0 license](LICENSE); retain the license and provide corresponding source when distributing binaries.

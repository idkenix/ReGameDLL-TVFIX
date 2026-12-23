# ReGameDLL CS — Teleport Saved Velocity Fix (TVFIX)

[English](#english) · [Русский](#русский) · [Upstream documentation](README.upstream.md)

## English

TVFIX is a fork of [ReGameDLL_CS](https://github.com/s1lentq/ReGameDLL_CS) 5.26.0.668 for CS 1.6 Speedrun, KZ and BunnyHop servers. It preserves player velocity through selected teleports. If a player holds **A** or **D** while the teleport turns the camera, TVFIX compensates for movement commands that still use the previous view angle. You can keep your current `sv_airaccelerate` setting.

### Mapping in JACK

![JACK setup for a teleport with a 90° turn](docs/jack_teleport_setup_en.png)

1. Create a brush at the entrance and apply the `AAATRIGGER` texture.
2. Select the brush, press **Ctrl+T** and choose `trigger_teleport`.
3. Place an `info_teleport_destination` at the exit. Leave enough room for the player.
4. Open each entity’s properties with **Alt+Enter** and enter the values below.

   | Entity | Name (`targetname`) | Target (`target`) | Angle |
   |---|---|---|---|
   | `trigger_teleport` | `teleport_save_velocity` | `exit_01` | — |
   | `info_teleport_destination` | `exit_01` | — | `90` |

5. Set **Angle** to the desired exit direction. The example uses 90°. Compile the map and test it on a server running TVFIX.

Use `teleport_save_velocity` for every entrance that should preserve velocity. Give each exit a unique **Name** such as `exit_01` or `exit_02`. Set the entrance’s **Target** to that name. Other teleports keep their standard behavior. No custom FGD or extra spawnflags are required.

### Server installation

1. Stop the server and back up the current game library.
2. Replace `cstrike/dlls/mp.dll` on Windows x86 or `cstrike/dlls/cs.so` on Linux x86.
3. Disable any other teleport velocity fixes. Copy the TVFIX settings from [dist/game.cfg](dist/game.cfg) into your existing `cstrike/game.cfg`.
4. Start the server and check `game version` and `sv_teleport_velocity_mode` in the server console.

TVFIX runs inside the server GameDLL. Players do not need to install anything.

### Configuration

```cfg
sv_teleport_velocity_mode 1
sv_teleport_velocity_sync 1
sv_teleport_velocity_timeout 500
sv_teleport_velocity_debug 0
```

| Cvar | Behavior |
|---|---|
| `sv_teleport_velocity_mode` | `0` disables TVFIX. `1` rotates horizontal velocity by the change in view angle. `2` directs horizontal velocity along the exit angle. Both active modes preserve vertical velocity, including during a fall. |
| `sv_teleport_velocity_sync` | `1` corrects movement commands that still use the pre-teleport view angle. `0` disables correction. |
| `sv_teleport_velocity_timeout` | Maximum correction time in milliseconds (0–2000). Correction ends early when the client’s view angle is closer to the exit angle. `0` disables correction. |
| `sv_teleport_velocity_debug` | `0` disables logging. `1` prints one diagnostic line per TVFIX teleport. |

**Upgrading from 1.0.0?** Replace the four TVFIX settings in `cstrike/game.cfg` with the block above, keeping your preferred values.

Normal movement physics and engine speed limits still apply. Before deploying, test both strafe directions at high ping, during sharp mouse turns and through consecutive teleports.

### Build

In GitHub Actions, select **Build TVFIX Windows and Linux x86** → **Run workflow**. Download `TVFIX-Win32` or `TVFIX-Linux32` from the successful run. See the [build instructions](TVFIX_BUILD.md).

## Русский

TVFIX — модификация [ReGameDLL_CS](https://github.com/s1lentq/ReGameDLL_CS) 5.26.0.668 для серверов CS 1.6 в режимах Speedrun, KZ и BunnyHop. Она сохраняет скорость игрока при прохождении выбранных телепортов. Если игрок держит **A** или **D**, а телепорт поворачивает камеру, TVFIX корректирует команды движения, которые клиент ещё отправляет с прежним углом обзора. Менять `sv_airaccelerate` не нужно.

### Настройка в JACK

![Настройка телепорта в JACK с поворотом на 90°](docs/jack_teleport_setup_en.png)

1. Создай браш на входе в телепорт и нанеси текстуру `AAATRIGGER`.
2. Выдели браш, нажми **Ctrl+T** и выбери `trigger_teleport`.
3. Размести `info_teleport_destination` в точке выхода. Оставь достаточно места для игрока.
4. Открой свойства каждого объекта через **Alt+Enter** и заполни поля по таблице.

   | Объект | Name (`targetname`) | Target (`target`) | Angle |
   |---|---|---|---|
   | `trigger_teleport` | `teleport_save_velocity` | `exit_01` | — |
   | `info_teleport_destination` | `exit_01` | — | `90` |

5. В поле **Angle** задай направление выхода. В примере это 90°. Скомпилируй карту и проверь телепорт на сервере с TVFIX.

Всем входам, которые должны сохранять скорость, задай имя `teleport_save_velocity`. Каждому выходу дай уникальное имя в поле **Name**, например `exit_01` или `exit_02`. Укажи это же имя в поле **Target** соответствующего входа. Остальные телепорты работают как обычно. Дополнительные флаги и специальный FGD не нужны.

### Установка на сервер

1. Останови сервер и сделай резервную копию текущей игровой библиотеки.
2. Замени `cstrike/dlls/mp.dll` на Windows x86 или `cstrike/dlls/cs.so` на Linux x86.
3. Отключи другие плагины сохранения скорости при телепортации. Скопируй блок TVFIX из [dist/game.cfg](dist/game.cfg) в свой `cstrike/game.cfg`.
4. Запусти сервер и проверь `game version` и `sv_teleport_velocity_mode` в серверной консоли.

TVFIX встроен в серверную GameDLL. Игрокам ничего устанавливать не нужно.

### Квары

```cfg
sv_teleport_velocity_mode 1
sv_teleport_velocity_sync 1
sv_teleport_velocity_timeout 500
sv_teleport_velocity_debug 0
```

| Квар | Описание |
|---|---|
| `sv_teleport_velocity_mode` | `0` — выключить TVFIX. `1` — повернуть горизонтальный вектор скорости на угол поворота камеры. `2` — направить его вдоль выхода. Оба режима сохраняют вертикальную скорость, в том числе при падении. |
| `sv_teleport_velocity_sync` | `1` — корректировать команды движения с прежним углом обзора. `0` — отключить коррекцию. |
| `sv_teleport_velocity_timeout` | Максимальное время коррекции в миллисекундах (0–2000). Коррекция заканчивается раньше, когда угол обзора клиента становится ближе к углу выхода. Значение `0` отключает коррекцию. |
| `sv_teleport_velocity_debug` | `0` — выключить отладку. `1` — выводить одну строку в консоль при каждом срабатывании телепорта TVFIX. |

**При обновлении с 1.0.0** замени четыре настройки TVFIX в `cstrike/game.cfg` блоком выше и перенеси свои значения.

Физика движения и ограничения скорости движка остаются в силе. Перед установкой на основной сервер проверь оба стрейфа при высоком пинге, резких поворотах мыши и прохождении нескольких телепортов подряд.

### Сборка

В GitHub Actions выбери **Build TVFIX Windows and Linux x86** → **Run workflow**. После успешной сборки скачай `TVFIX-Win32` или `TVFIX-Linux32`. Подробности в [инструкции по сборке](TVFIX_BUILD.md).

## Credits & license

TVFIX is an independent fork of [ReGameDLL_CS](https://github.com/s1lentq/ReGameDLL_CS). See [README.upstream.md](README.upstream.md) for the original credits and documentation. When distributing binaries, include the [GPL-3.0 license](LICENSE) and provide the corresponding source code.

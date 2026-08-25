# Borrowed Time

A 1-4 player cooperative third-person timeline-hopping action-adventure prototype for **Unreal
Engine 5**. Four Timekeepers - Historian (Past), Scout (Present), Engineer (Near Future) and Echo
(Far Future) - work from a shared clockwork Workshop and travel into four simultaneous versions of
the same city district to stop the Shattered Clock Tower from exploding.

This repository is a **vertical-slice engineering scaffold**: a complete, data-driven C++
architecture for every system the design calls for (timelines, roles, portals, combat, AI
companions, the shared boss, the Workshop hub, save/progression, multiplayer/replication), built so
Blueprints, meshes, animations, VFX, audio and level layout can be authored directly on top of it in
the Unreal Editor. No paid assets are required or referenced anywhere in the project.

## What's implemented vs. what's left for content

**Implemented in C++** (`Source/BorrowedTime/`): all gameplay systems, replication, RPCs, save
system, data-asset schemas, and the module/plugin/config wiring needed to open the project and start
building on top of it immediately - see [Architecture overview](#architecture-overview) below.

**Left as editor/content work** (tracked as folder-level `README.md` files under `Content/`):
meshes, animations, Blueprint subclasses of the provided C++ base classes (e.g. `BP_Historian`
from `ABTCharacterBase`), UMG widget trees (children of `UBTHUDWidget`), Niagara systems,
MetaSounds, Behavior Trees/Blackboards, and the actual level layouts for the Workshop and the four
Shattered Clock Tower timelines. Every C++ class that needs one exposes `BlueprintImplementableEvent`
hooks so this content work never requires touching C++.

This split is deliberate and matches the brief's development priority list: systems and replication
first, so the game is *architecturally* complete and testable in multiplayer from day one, with
content filling in around it.

## Requirements

- **Unreal Engine 5.4** (set in `BorrowedTime.uproject`; 5.3+ should also work).
- A C++ toolchain for your platform (Visual Studio 2022 w/ "Game development with C++" on Windows,
  Xcode on macOS, or clang on Linux).
- No paid Marketplace assets - the project only depends on built-in Epic plugins (Enhanced Input,
  Gameplay Abilities, Niagara, Online Subsystem, Gameplay/State Tree, CommonUI).

## Getting started

1. Right-click `BorrowedTime.uproject` and choose **Generate Visual Studio project files** (or run
   `GenerateProjectFiles` for your platform) so the `Source/` module gets a build target.
2. Open `BorrowedTime.uproject`. The editor will offer to build missing modules - accept, or build
   the `BorrowedTimeEditor` target from your IDE first.
3. Once compiled, the editor opens on the default map (`/Game/Maps/M_Workshop`, per
   `Config/DefaultEngine.ini`). Author that level (and `M_ShatteredClockTower` + its four timeline
   sub-levels) per the `Content/` folder READMEs, or drop in temporary greybox geometry to iterate
   on gameplay first.
4. Create Blueprint subclasses of the C++ base classes you need art/behaviour for (see
   [Class reference](#class-reference)) and set them as the relevant `DefaultPawnClass` /
   `TSubclassOf` properties on the game modes and data assets.

## Controls

Everything routes through **Enhanced Input** (`Source/BorrowedTime/Input/BTInputConfig.h`), so
gamepad and keyboard/mouse are both first-class - create one `UInputAction` per entry below, add
gamepad *and* KBM bindings to a single `UInputMappingContext`, and assign both the actions and the
mapping context to a `UBTInputConfig` data asset referenced by your character/controller Blueprints.

| Action | Keyboard/Mouse | Gamepad | Notes |
|---|---|---|---|
| Move | WASD | Left Stick | `BTCharacterBase::Input_Move` |
| Look | Mouse | Right Stick | `Input_Look` |
| Jump | Space | Face Button Down | `Input_Jump` |
| Interact | E | Face Button West | Context-sensitive prompt via `IBTInteractable` |
| Light Attack | Left Mouse Button | Right Trigger | `CombatComponent::TryLightAttack` |
| Heavy Attack | Right Mouse Button | Left Trigger | `TryHeavyAttack` |
| Dodge | Left Ctrl | Face Button Right | Grants brief invulnerability |
| Block (hold) | Right Mouse Button (hold) / Q | Left Bumper (hold) | `SetBlocking` |
| Role Ability | Q / F | Right Bumper | Historian/Scout/Engineer/Echo starting ability |
| Ping | Middle Mouse | D-Pad Down | World-space ping seen by the whole party |
| Companion Radial Menu (hold) | Tab | D-Pad Up | Issue commands to AI companions |
| Pause / Settings | Escape | Menu Button | |

## Hosting & multiplayer

- **Listen-server hosting**: `UBTGameInstance::HostSession` creates an online session (via
  `OnlineSubsystemNull` by default - swap the `[/Script/OnlineSubsystem.OnlineSubsystem]` /
  `DefaultPlatformService` in `Config/DefaultEngine.ini` and enable the relevant plugin, e.g. Steam,
  for real online play) and `ServerTravel`s to the Workshop with `?listen`, so the host plays
  alongside up to 3 joining players.
- **Lobby / joining**: `UBTGameInstance::FindSessions` + `JoinSessionByIndex` back a simple lobby
  widget (author `WBP_Lobby` on top of these - the C++ side is session-complete).
- **Player reconnect**: sessions are created with `bAllowJoinInProgress = true`. `ABTMissionGameMode`
  re-runs `FillEmptyRolesWithCompanions` on every `PostLogin`, so a role temporarily covered by an AI
  companion is handed back the moment the human reconnects and claims it. `bUseSeamlessTravel = true`
  on both game modes keeps `ABTPlayerState` (role, ready flag, Time Fragments) intact across the
  Workshop -> Mission -> Workshop trip.
- **Replication**: every gameplay-relevant piece of state is server-authoritative and replicated -
  see [Replication summary](#replication-summary) below.

### Testing with four players in the Unreal Editor

1. Editor Preferences -> **Level Editor > Play** -> set **Number of Players** to 4 (or use the Play
   dropdown's "Advanced Settings").
2. Set **Net Mode** to **Play As Listen Server**.
3. Optionally tick **Run Under One Process** off if you want four separate editor processes (closer
   to real network conditions); leave it on for fast iteration.
4. Hit Play. Four `ABTPlayerController`/`ABTCharacterBase` pairs spawn in the Workshop, each fully
   replicated to the others - walk up to the mission map table, pick roles/objectives, ready up, and
   travel to The Shattered Clock Tower together.
5. To test with fewer than 4 players plus AI companions, just reduce **Number of Players** - empty
   Timekeeper roles are filled automatically by `ABTMissionGameMode::FillEmptyRolesWithCompanions`.
6. To test a real network build instead of PIE: package two builds (or use `-server`/one packaged
   client + PIE as host), launch the host with `BorrowedTime.exe M_Workshop -log`, and join clients
   via the in-game lobby or `open <host-ip>` from the console.

## Architecture overview

```
Source/BorrowedTime/
  Core/       BTGameInstance, BTGameStateBase, BTPlayerState, BTPlayerController, BTCharacterBase,
              BTTypes (shared enums + colour/symbol lookup), BTInteractable (interaction interface)
  Timeline/   TimelineStateManager (shared cross-timeline fact ledger), TimelineLinkedActor
              (per-object base that reacts to changes made in *other* timelines)
  Roles/      RoleAbilityComponent (Historian/Scout/Engineer/Echo starting abilities)
  Portals/    TimePortal (limited-use, preview + collect flow), PortalTransferableComponent
  Combat/     HealthComponent, CombatComponent (light/heavy/dodge/block), TimeEchoComponent
              (downed-but-not-spectating state), ReviveComponent
  AI/         BTAICompanionController, BTEnemyCharacter + 3 concrete enemy types,
              BTChronophageBoss + BTChronophageBossManager (shared multi-timeline boss fight)
  Workshop/   BTWorkshopGameMode, WorkshopStationBase, MissionMapTable (role/ready-check flow)
  Mission/    BTMissionGameMode, BTMissionGameState, ClockLoopTimerComponent (20-min loop),
              ObjectiveComponent, MissionCheckpointComponent
  SaveSystem/ BTSaveGame (shared co-op progression), BTSaveGameSubsystem
  Data/       Mission / Equipment / Upgrade / TimelineVisual / Enemy data assets
  UI/         BTHUDWidget (typed binding base for the clockwork HUD)
  Input/      BTInputConfig (Enhanced Input data asset wrapper)
```

### The cross-timeline state system

Every world object whose look or behaviour must change based on *another* timeline's events
derives from `ATimelineLinkedActor` and sets a `LinkID` shared by its counterpart in the other three
timeline sub-levels. Any Blueprint action calls `RecordStateChange(StateTag)`, which writes to the
single `ATimelineStateManager` placed in the mission level (an always-relevant `AInfo`, so late
joiners get the full history for free on initial replication). Every linked actor listening for that
`LinkID` re-evaluates via the `OnLinkedStateChanged` Blueprint event, independent of which timeline
caused the change.

This is the mechanism behind the required example puzzle: the Historian repairs a water channel in
the Past (`RecordStateChange("State.Repaired")`); the Present-timeline fountain, the Near-Future
facility valve and the Far-Future flooded ruin are three more `ATimelineLinkedActor`s sharing that
`LinkID`, and each decides independently how *their* era reacts - one starts flowing, the others may
do nothing until later steps record their own tags. Chain enough of these together (channel ->
turbine -> facility -> transmitter -> portal -> chamber -> core -> portal-back) and you get the full
cooperative puzzle described in the brief, entirely from replicated data with no direct
timeline-to-timeline coupling in code.

### The Chronophage (shared multi-timeline boss)

Four `ABTChronophageBoss` instances (one per timeline sub-level) register with a single
`ABTChronophageBossManager`, which owns the *real* shared health pool and a rotating
`VulnerableTimeline`. Only the instance matching the currently vulnerable timeline can take damage;
depleting its local health chunk drains the shared pool and rotates to the next timeline. This is
what makes "no single player can complete the full boss mechanic alone" literally true: whoever is
in the vulnerable timeline can only chip away one phase before the fight moves on, so the fight
cannot finish without every role eventually taking their turn (and, per design, doing their own
role-appropriate task alongside it - wire that up in the boss's per-timeline Blueprint).

### Time Echo / revive flow

`UBTHealthComponent::OnDowned` (fired when health hits zero) is bound by `UBTTimeEchoComponent`,
which puts the player into `EBTLifeState::TimeEcho` instead of destroying/spectating them - they can
still move within a capped radius, ping, and mark things. A teammate's `UBTReviveComponent` can bring
them back over a few seconds, or a mission Blueprint watching `ATimelineStateManager::OnStateChanged`
can call `ReviveToAlive()` directly when an earlier timeline event that caused the defeat gets undone.

### Replication summary

Everything below is server-authoritative with the listed properties replicated (see each class's
`GetLifetimeReplicatedProps`):

- **Players**: role, ready state, life state, Time Fragments (`ABTPlayerState`); health, combat
  state, invulnerability, life state, ability cooldown, portal energy (per-component).
- **Enemies/boss**: health per `UBTHealthComponent`; shared boss health + vulnerable timeline on
  `ABTChronophageBossManager`.
- **Puzzles/timeline state**: the full `FBTTimelineStateChange` history on `ATimelineStateManager`.
- **Doors/equipment/objects**: any `ATimelineLinkedActor` or `AWorkshopStationBase` subclass -
  replicate additional per-object state the same way (`Replicated` + `GetLifetimeReplicatedProps`).
- **Portals**: energy remaining and pending-transfer previews on `ATimePortal`.
- **Mission**: loop countdown, objective list/completion, checkpoint transform on
  `ABTMissionGameState`'s components.

## Scalable graphics & UE5 feature usage

`Config/DefaultEngine.ini` enables Lumen (dynamic GI + reflections), virtual shadow maps and
Nanite by default, and defines the `sg.*` scalability groups the in-game Settings screen should bind
to (author `WBP_Settings` calling `UGameUserSettings::SetOverallScalabilityLevel` / the individual
`Set*Quality` setters - no C++ needed). Author environment meshes as Nanite-enabled statics where
practical; MetaSounds/Niagara/Gameplay Tags/State Tree/Behavior Trees are all enabled via the plugin
list in `BorrowedTime.uproject` and referenced by the relevant systems above.

## Project settings reference

- `Config/DefaultEngine.ini` - default map, Lumen/Nanite/shadow settings, Enhanced Input as the
  default input classes, online subsystem, max players (4).
- `Config/DefaultGame.ini` - project identity, scalability defaults, shared save-slot name.
- `Config/Tags/BorrowedTimeTags.ini` - native Gameplay Tags for timelines, roles, life states,
  abilities, combat actions, enemies, portal payload types, Workshop stations and mission objectives.

## Extending the prototype

- **New mission**: create a `UBTMissionDataAsset`, a new level (+ 4 timeline sub-levels if it
  follows the same pattern), add it to a `AMissionMapTable::AvailableMissions` array. No code
  changes required.
- **New enemy type**: subclass `ABTEnemyCharacter` (see the three existing types for the pattern),
  author a Behavior Tree, add a `UBTEnemyDataAsset` entry.
- **New equipment/upgrade**: add a `UBTEquipmentDataAsset` / `UBTUpgradeDataAsset` instance and chain
  it via `NextUpgrade` / `Prerequisites`.
- **New Workshop station**: subclass `AWorkshopStationBase`, implement `OpenStationUI`.

# Quake II — Fantasy Adventure Mod

## Overview

This modification transforms Quake II into a fantasy action-adventure game featuring magic, elemental affinities, medieval combat, equipment, and exploration.

The project uses the original Quake II source code and existing levels, with custom gameplay systems implemented in C.

## Installation

1. Install the original Quake II.
2. Create a folder named `fantasy` inside the Quake II installation directory.
3. Copy the compiled `gamex86.dll` into the `fantasy` folder.
4. Launch Quake II with the following launch options:

   `+set game fantasy +map base1`

## Building from Source

1. Open the Quake II solution in Visual Studio.
2. Select Release and Win32.
3. Build the game project.
4. Copy the generated `gamex86.dll` from `game/release/` into the fantasy mod folder.

## Mana System

- Maximum mana: 100
- Mana regeneration: 10 per second
- Active affinity consumption: 2 per second
- Mana regeneration is disabled while an affinity is active.
- Affinities automatically deactivate when mana is depleted.

## Utility Spells

| Spell | Mana Cost | Description |
|---|---:|---|
| Heal | 20 | Restores 25 health. |
| Light | 10 | Illuminates the surrounding area for 30 seconds. |
| Leap | 15 | Performs an enhanced jump. |
| Haste | 20 | Temporarily increases movement speed. |
| Telekinesis | 15 | Activates compatible buttons from a distance. |

## Elemental Affinities

Only one elemental affinity can be active at a time. Affinities provide unique combat or exploration benefits while consuming mana.

| Affinity | Description |
|---|---|
| Fire | Applies burning damage to enemies. |
| Ice | Temporarily slows enemy movement. |
| Air | Reduces gravity and enhances Haste. |
| Earth | Reduces incoming damage and prevents fall damage. |
| Lightning | Chains additional damage to nearby enemies. |

Activating an already active affinity deactivates it. Activating a different affinity replaces the current one.

## Console Commands

### General Commands

| Command | Description |
|---|---|
| `fantasyhelp` | Displays the fantasy mod help screen. |

### Utility Spells — Manual Usage

| Command | Description |
|---|---|
| `cast heal` | Cast Heal. |
| `cast light` | Cast Light. |
| `cast leap` | Cast Leap. |
| `cast haste` | Cast Haste. |
| `cast telekinesis` | Cast Telekinesis. |

### Elemental Affinities — Manual Usage

| Command | Description |
|---|---|
| `affinity fire` | Toggle Fire affinity. |
| `affinity ice` | Toggle Ice affinity. |
| `affinity air` | Toggle Air affinity. |
| `affinity earth` | Toggle Earth affinity. |
| `affinity lightning` | Toggle Lightning affinity. |
| `affinity none` | Deactivate the current affinity. |

## Additional Gameplay Systems

The following systems are currently in development:

- Medieval weapons
- Utility and elemental wands
- Equipable armor
- Five passive accessories
- Updated HUD
- Adventure level progression

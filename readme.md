# Windou — A Quake II RPG

## Overview

Windou is a fantasy adventure modification of Quake II that introduces medieval combat, magical abilities, elemental affinities, equipable armor, and passive accessories.

The modification transforms traditional Quake II gameplay into an action RPG experience focused on melee combat, exploration, spellcasting, and equipment customization.

## Installation

1. Install the original Quake II.
2. Create a folder named `fantasy` inside the Quake II installation directory.
3. Place the compiled `gamex86.dll` and accompanying configuration files inside the `fantasy` folder.
4. Launch the original Quake II executable using the following arguments:

```text
+set game fantasy +map base1
```

## Building from Source

1. Clone the Windou repository.
2. Open the Quake II solution in Visual Studio.
3. Select the Release configuration and Win32 platform.
4. Build the `game` project.
5. Copy the generated `gamex86.dll` into the `fantasy` directory.

## Medieval Weapons

The player starts with all five medieval weapons in their inventory. Weapons can be switched at any time and do not require traditional ammunition.

| Key | Weapon | Description |
|---|---|---|
| 1 | Sword | Fast melee weapon dealing 35 damage. |
| 2 | Greatsword | Heavy melee weapon dealing 80 damage with increased range. |
| 3 | Shield | Reduces frontal damage by 80% while blocking. |
| 4 | Utility Wand | Casts the selected utility spell. |
| 5 | Elemental Wand | Activates or deactivates the selected elemental affinity. |

Blocking with the shield reduces movement speed by 50%.

## Mana System

Mana is the resource used to cast utility spells and maintain elemental affinities.

| Attribute | Value |
|---|---:|
| Maximum Mana | 100 |
| Mana Regeneration | 10 per second |
| Active Affinity Drain | 2 per second |
| Regeneration with Wisdom Ring | 20 per second |

Mana regenerates when no elemental affinity is active. Active affinities automatically deactivate when mana is depleted.

## Utility Spells

Utility spells provide abilities that assist with combat, movement, and exploration.

Equip the Utility Wand and use Q or E to select a spell. Press the attack button to cast it.

| Spell | Mana Cost | Effect |
|---|---:|---|
| Heal | 20 | Restores 25 health. |
| Light | 10 | Illuminates the surrounding area for 30 seconds. |
| Leap | 15 | Launches the player upward. |
| Haste | 20 | Increases movement speed for 10 seconds. |
| Telekinesis | 15 | Activates distant buttons. |

## Elemental Affinities

Elemental affinities provide offensive and defensive enhancements. Only one affinity can be active at a time.

Equip the Elemental Wand and use Q or E to select an affinity. Press the attack button to activate it. Activating the same affinity again disables it.

| Affinity | Effect |
|---|---|
| Fire | Applies burning damage to enemies. |
| Ice | Slows enemy movement. |
| Air | Reduces gravity and enhances Haste. |
| Earth | Reduces incoming damage by 30% and prevents fall damage. |
| Lightning | Chains additional damage to nearby enemies. |

## Equipable Armor

Armor pieces provide cumulative damage resistance. Each piece can be equipped or removed independently.

| Armor Piece | Damage Resistance |
|---|---:|
| Helmet | 5% |
| Chestplate | 15% |
| Leggings | 10% |
| Boots | 5% |
| Full Set | 35% |

## Passive Accessories

Magical rings provide passive bonuses while equipped. Multiple rings can be equipped simultaneously.

| Ring | Effect |
|---|---|
| Vitality | Increases maximum health by 25. |
| Protection | Reduces incoming damage by 15%. |
| Regeneration | Restores 2 health per second. |
| Swiftness | Increases movement speed by 25%. |
| Wisdom | Doubles mana regeneration. |

## Controls

### Movement and Combat

| Key | Action |
|---|---|
| W | Move forward |
| A | Move left |
| S | Move backward |
| D | Move right |
| Mouse / Touchpad | Look around |
| Space | Jump |
| Ctrl | Crouch |
| Left Mouse Button / F | Attack, block, or cast |
| 1 | Equip Sword |
| 2 | Equip Greatsword |
| 3 | Equip Shield |
| 4 | Equip Utility Wand |
| 5 | Equip Elemental Wand |
| Q | Previous spell or affinity |
| E | Next spell or affinity |

### Inventory and Interface

| Key | Action |
|---|---|
| Tab | Open or close inventory |
| Up Arrow | Previous inventory item |
| Down Arrow | Next inventory item |
| Enter | Equip or unequip selected item |
| F1 | Open help screen |
| ~ | Open developer console |

## Console Commands

All fantasy abilities and equipment can also be accessed manually through the developer console.

### General

| Command | Description |
|---|---|
| `fantasyhelp` | Display the Windou help screen. |

### Weapons — Manual Usage

- `use Sword`
- `use Greatsword`
- `use Shield`
- `use Utility Wand`
- `use Elemental Wand`

### Utility Spells — Manual Usage

- `cast heal`
- `cast light`
- `cast leap`
- `cast haste`
- `cast telekinesis`

### Elemental Affinities — Manual Usage

- `affinity fire`
- `affinity ice`
- `affinity air`
- `affinity earth`
- `affinity lightning`
- `affinity none`

### Spell Selection — Manual Usage

- `cyclespell next`
- `cyclespell prev`

### Armor — Manual Usage

- `armor helmet`
- `armor chestplate`
- `armor leggings`
- `armor boots`

### Accessories — Manual Usage

- `ring vitality`
- `ring protection`
- `ring regeneration`
- `ring swiftness`
- `ring wisdom`

Armor and accessory commands toggle the corresponding equipment on or off.

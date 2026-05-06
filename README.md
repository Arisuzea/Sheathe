# Sheathe

Sheathe is an SKSE plugin that automatically sheathes the player's weapon after a configurable period of inactivity.

This is a native C++ rewrite of my original Papyrus version, which worked but relied heavily on polling and had a recursion issue in its sheathing logic.

---

## Background

The original implementation was written entirely in Papyrus.

It used a one-second update loop to monitor weapon state, player input, menu activity, and animation events. While functional, it was inefficient and had a major flaw in its sheathing routine: if the weapon failed to sheathe properly, the script could recursively call itself until it succeeded.

This rewrite moves that logic into a native SKSE plugin built with CommonLibSSE NG.

Most state changes are now handled through event sinks instead of constant polling, and the recursion issue has been removed entirely.

---

## How It Works

When your weapon is drawn, the plugin tracks player activity.

The inactivity timer resets when:

- You attack
- You block
- You perform actions tied to weapon usage

If the configured inactivity threshold is reached, the plugin will automatically sheathe your weapon.

Auto-sheathe will not trigger when:

- You are in combat
- You are airborne
- A menu is open

If dialogue begins while your weapon is drawn, your weapon can be sheathed immediately depending on your configuration settings.

When menus are opened, the inactivity timer pauses. Once menus close, the timer resumes normally.

---

## Requirements

- Skyrim Special Edition
- Skyrim Anniversary Edition
- Skyrim VR (if using the VR build)
- SKSE64 / SKSEVR
- Address Library for SKSE Plugins

---

## Installation

Install using your preferred mod manager, or manually place the files into your Skyrim directory.

Plugin location:

```text
Data/SKSE/Plugins/Sheathe.dll
```

Configuration file:

```text
Data/SKSE/Plugins/Sheathe.ini
```

If the configuration file is missing, default values will be used.

---

## Configuration

Example configuration:

```ini
[General]

; Seconds of inactivity before auto-sheathe triggers
sheathe_delay = 8.0

; Sheathe weapon when dialogue starts
sheathe_on_dialogue = true

; Enable idle timer sheathing
sheathe_on_timer = true
```

All settings are optional.

Missing or invalid values fall back to internal defaults.

---

## Differences From the Papyrus Version

The original Papyrus version could recursively retry the sheathe action if it failed.

That behavior has been removed entirely.

The native version performs a single sheathe request and allows normal state checks to determine whether additional action is needed later.

The old global polling loop has also been reduced significantly.

Menu state, animation events, and input handling are now event-driven where possible.

A lightweight timer check still exists for inactivity tracking.

---

## Building From Source

Requirements:

- xmake 3.0.1 or newer
- MSVC with C++23 support
- CommonLibSSE NG

Build commands:

```bash
# SE + AE (default)
xmake

# SE only
xmake f --skyrim_se=true
xmake

# AE only
xmake f --skyrim_ae=true
xmake

# VR only
xmake f --skyrim_vr=true
xmake
```

Build output:

```text
build/Sheathe/SKSE/Plugins/
```

---

## Known Limitations

Certain mod-added behaviors that override normal weapon handling may interfere with automatic sheathing.

Mods that heavily alter combat behavior, animation graphs, or input systems may require additional compatibility testing.

---

## License

GPL-3.0

See the `LICENSE` file for full details.

# Just Enough Professions for Bedrock

[日本語](README.ja.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md)

![Just Enough Professions for Bedrock](docs/images/screenshot.png)

Shows which job site block gives each villager profession, as a [LeviLamina](https://github.com/LiteLDev/LeviLamina) client mod for Minecraft: Bedrock Edition. It is a port of the Java Edition mod [Just Enough Professions](https://github.com/Mrbysco/JustEnoughProfessions) by Mrbysco, and an add-on for [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock).

> This is an unofficial port, not affiliated with Mrbysco, the Just Enough Professions project, Mojang or Microsoft. Please do not report problems with this port to the original project.

## Requirements

| | Version |
|---|---|
| Minecraft: Bedrock Edition | 1.26.60 (Windows) |
| LeviLamina | 26.60.x |
| [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) | 0.1.0 or later |

Client mod.

## Installation

**lip**

```
lip install github.com/ch1-k-mc/JustEnoughProfessions-Bedrock
```

Run it in the game directory of your LeviLamina client. Install Just Enough Items for Bedrock too.

**Manual**: download `JustEnoughProfessions-client-windows-x64.zip` from [Releases](../../releases) and extract the `JustEnoughProfessions` folder into `mods/`.

## Usage

Open your inventory and use Just Enough Items as usual.

| Key | Action |
|---|---|
| `R` on a job site block (for example a composter) | Show the profession that uses it |
| `U` on an emerald or a villager spawn egg | Show all professions |
| Hold `Shift` | Show the profession ID instead of its name |

## Features

- A **Professions** recipe category with one entry for each profession that has a job site: the villager in its profession outfit, the profession name and the job site blocks
- Emerald and villager spawn egg as catalysts
- Professions, outfits and job sites are read from the game data at run time
- English, Japanese and Chinese (Simplified / Traditional)

## Known limitations

- The villager does not turn to follow the mouse.
- Only vanilla professions are shown. Professions added by add-ons are not read.

## Building

Requires [xmake](https://xmake.io) and Visual Studio 2022 or later with clang-cl.

```
xmake f -y -p windows -a x64 -m release
xmake
```

The mod is written to `bin/JustEnoughProfessions`.

## License

MIT. See [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).

# Notice

**Just Enough Professions for Bedrock** is an **unofficial port** of the Java Edition mod Just Enough Professions to Minecraft: Bedrock Edition on LeviLamina. It is not affiliated with or endorsed by Mrbysco, the Just Enough Professions project, Mojang or Microsoft. "Minecraft" is a trademark of Mojang Synergies AB.

## License

The whole project is distributed under the **MIT License** ([LICENSE](LICENSE)). When redistributing, keep `LICENSE` and this notice.

## Original work

### Just Enough Professions (JEP)

- Author: Mrbysco, and contributors
- Copyright (c) 2020 Mrbysco
- Source: [Mrbysco/JustEnoughProfessions](https://github.com/Mrbysco/JustEnoughProfessions), branch `multi/26.3`, commit `08ef47c2b8d63daeafd6081d5fc0ed2fdaff1e5b`
- License: **MIT**
- Changes: rewritten from Java to C++. The JEI plugin was replaced with the C API of Just Enough Items for Bedrock. Professions, villager outfits and job sites are read from the Bedrock game data instead of the Java registries. The villager does not follow the mouse.

### Included assets

The textures in `assets/textures/gui` and the language files `en_us`, `ja_jp` and `zh_cn` in `assets/lang` come from the original project. `zh_tw` was translated for this port.

### Just Enough Items for Bedrock C API

`include/jei/JeiApi.h` is the C API header of [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) (MIT).

## Not included

This project contains no Minecraft game files. Villager models, profession names and job sites are read from the game at run time. The mod icon (`docs/images/icon.png`) was made for this port.

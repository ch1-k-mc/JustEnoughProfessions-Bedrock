# Just Enough Professions for Bedrock

[English](README.md) | [日本語](README.ja.md) | [繁體中文](README.zh-TW.md)

![Just Enough Professions for Bedrock](docs/images/screenshot.png)

显示每种村民职业对应的工作站点方块的 Minecraft 基岩版 [LeviLamina](https://github.com/LiteLDev/LeviLamina) 客户端模组。它是 Mrbysco 的 Java 版模组 [Just Enough Professions](https://github.com/Mrbysco/JustEnoughProfessions) 的移植，也是 [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) 的附加组件。

> 这是非官方移植，与 Mrbysco、Just Enough Professions 项目、Mojang 和 Microsoft 无关。请不要向原项目报告本移植的问题。

## 运行环境

| | 版本 |
|---|---|
| Minecraft 基岩版 | 1.26.60（Windows） |
| LeviLamina | 26.60.x |
| [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) | 0.1.0 及以上 |

客户端模组。

## 安装

**lip**

```
lip install github.com/ch1-k-mc/JustEnoughProfessions-Bedrock
```

在 LeviLamina 客户端的游戏目录中运行。同时需要安装 Just Enough Items for Bedrock。

**手动**：从 [Releases](../../releases) 下载 `JustEnoughProfessions-client-windows-x64.zip`，将 `JustEnoughProfessions` 文件夹解压到 `mods/`。

## 使用方法

打开物品栏，像平常一样使用 Just Enough Items。

| 按键 | 作用 |
|---|---|
| 在工作站点方块（例如堆肥桶）上按 `R` | 显示使用该方块的职业 |
| 在绿宝石或村民刷怪蛋上按 `U` | 显示所有职业 |
| 按住 `Shift` | 显示职业 ID 而不是名称 |

## 功能

- “职业”配方分类：每个有工作站点的职业一项，显示穿着职业服装的村民、职业名称和工作站点方块
- 催化剂为绿宝石和村民刷怪蛋
- 职业、服装和工作站点在运行时从游戏数据读取
- 英语、日语、中文（简体／繁体）

## 已知限制

- 村民不会转向鼠标。
- 只显示原版职业。不会读取附加包添加的职业。

## 构建

需要 [xmake](https://xmake.io) 和安装了 clang-cl 的 Visual Studio 2022 或更高版本。

```
xmake f -y -p windows -a x64 -m release
xmake
```

模组输出到 `bin/JustEnoughProfessions`。

## 许可证

MIT。请参阅 [LICENSE](LICENSE) 和 [NOTICE.md](NOTICE.md)。

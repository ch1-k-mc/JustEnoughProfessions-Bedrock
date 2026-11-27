# Just Enough Professions for Bedrock

[English](README.md) | [日本語](README.ja.md) | [简体中文](README.zh-CN.md)

![Just Enough Professions for Bedrock](docs/images/screenshot.png)

顯示每種村民職業對應的工作站點方塊的 Minecraft 基岩版 [LeviLamina](https://github.com/LiteLDev/LeviLamina) 用戶端模組。它是 Mrbysco 的 Java 版模組 [Just Enough Professions](https://github.com/Mrbysco/JustEnoughProfessions) 的移植，也是 [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) 的附加元件。

> 這是非官方移植，與 Mrbysco、Just Enough Professions 專案、Mojang 和 Microsoft 無關。請不要向原專案回報本移植的問題。

## 執行環境

| | 版本 |
|---|---|
| Minecraft 基岩版 | 1.26.60（Windows） |
| LeviLamina | 26.60.x |
| [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) | 0.1.0 以上 |

用戶端模組。

## 安裝

**lip**

```
lip install github.com/ch1-k-mc/JustEnoughProfessions-Bedrock
```

在 LeviLamina 用戶端的遊戲目錄中執行。同時需要安裝 Just Enough Items for Bedrock。

**手動**：從 [Releases](../../releases) 下載 `JustEnoughProfessions-client-windows-x64.zip`，將 `JustEnoughProfessions` 資料夾解壓縮到 `mods/`。

## 使用方法

開啟物品欄，像平常一樣使用 Just Enough Items。

| 按鍵 | 作用 |
|---|---|
| 在工作站點方塊（例如堆肥桶）上按 `R` | 顯示使用該方塊的職業 |
| 在綠寶石或村民生怪蛋上按 `U` | 顯示所有職業 |
| 按住 `Shift` | 顯示職業 ID 而不是名稱 |

## 功能

- 「職業」配方分類：每個有工作站點的職業一項，顯示穿著職業服裝的村民、職業名稱和工作站點方塊
- 催化劑為綠寶石和村民生怪蛋
- 職業、服裝和工作站點在執行時從遊戲資料讀取
- 英文、日文、中文（簡體／繁體）

## 已知限制

- 村民不會轉向滑鼠。
- 只顯示原版職業。不會讀取附加包新增的職業。

## 建置

需要 [xmake](https://xmake.io) 和安裝了 clang-cl 的 Visual Studio 2022 或更新版本。

```
xmake f -y -p windows -a x64 -m release
xmake
```

模組輸出到 `bin/JustEnoughProfessions`。

## 授權

MIT。請參閱 [LICENSE](LICENSE) 和 [NOTICE.md](NOTICE.md)。

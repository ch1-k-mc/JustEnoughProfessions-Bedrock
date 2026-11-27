# Just Enough Professions for Bedrock

[English](README.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md)

![Just Enough Professions for Bedrock](docs/images/screenshot.png)

村人の職業ごとに、仕事場になるブロックを見せる Minecraft 統合版の [LeviLamina](https://github.com/LiteLDev/LeviLamina) クライアント Mod です。Java 版の Mod [Just Enough Professions](https://github.com/Mrbysco/JustEnoughProfessions)（Mrbysco 作）の移植で、[Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) のアドオンです。

> 非公式の移植です。Mrbysco、Just Enough Professions の開発元、Mojang、Microsoft とは関係ありません。この移植の不具合を本家に報告しないでください。

## 動作環境

| | 版 |
|---|---|
| Minecraft 統合版 | 1.26.60（Windows） |
| LeviLamina | 26.60.x |
| [Just Enough Items for Bedrock](https://github.com/ch1-k-mc/JustEnoughItems-Bedrock) | 0.1.0 以降 |

クライアント Mod です。

## 導入

**lip**

```
lip install github.com/ch1-k-mc/JustEnoughProfessions-Bedrock
```

LeviLamina クライアントのゲームフォルダで実行します。Just Enough Items for Bedrock も入れてください。

**手動**: [Releases](../../releases) から `JustEnoughProfessions-client-windows-x64.zip` を落とし、`JustEnoughProfessions` フォルダを `mods/` に展開します。

## 使い方

インベントリを開き、いつもどおり Just Enough Items を使います。

| キー | 動き |
|---|---|
| 仕事場のブロック（堆肥箱など）で `R` | そのブロックを使う職業を出す |
| エメラルド・村人のスポーンエッグで `U` | すべての職業を出す |
| `Shift` を押したまま | 職業名の代わりに識別子を出す |

## 機能

- 「職業」のレシピのカテゴリ。仕事場のある職業ごとに、職業の服の村人・職業名・仕事場のブロックを出す
- 触媒はエメラルドと村人のスポーンエッグ
- 職業・服・仕事場はゲームのデータから実行時に読む
- 英語・日本語・中国語（簡体字・繁体字）

## 既知の制限

- 村人はマウスの方を向きません。
- バニラの職業だけを出します。アドオンで足された職業は読みません。

## ビルド

[xmake](https://xmake.io) と、clang-cl を入れた Visual Studio 2022 以降が要ります。

```
xmake f -y -p windows -a x64 -m release
xmake
```

`bin/JustEnoughProfessions` にできます。

## ライセンス

MIT です。[LICENSE](LICENSE) と [NOTICE.md](NOTICE.md) を見てください。

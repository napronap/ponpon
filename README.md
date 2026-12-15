[日本語版は下にあります](#日本語)

## PonPon (work in progress)

PonPon is a small single player riichi mahjong game.

It's mostly an experiment to learn a bit of C and make games without using an engine. Although I'm using raylib, the rest is all made by me.

Currently way incomplete, but I'm slowly advancing.

### How to run

Requires MSYS2 UCRT64 toolchain (uses UCRT64's `clang`)

1. Run `make`
2. Run `make run`

#### CMake and Sublime Text on Windows

The CMake presets use MSYS2 UCRT64 installed in `C:/msys64`. Install Clang,
CMake and Ninja in that environment, then run from the project directory:

```sh
cmake --preset ucrt64-debug
cmake --build --preset build
cmake --build --preset run
```

Open `ponpon.sublime-project` in Sublime Text. Select **Tools > Build System >
PonPon - CMake**, then use **Ctrl+B** to build or **Ctrl+Shift+B > Run** to run.
The **Configure** variant regenerates the build files after changing presets.
Add new `.c` files to `add_executable` in `CMakeLists.txt`.

CMake generates `build/compile_commands.json`, which clice discovers
automatically. The user-level LSP configuration must launch `clice serve`, with
`C:/msys64/ucrt64/bin` on its `PATH`. Enable one C/C++ language server at a time
to avoid duplicate diagnostics. The `run` target uses the project directory so
relative asset paths resolve correctly.

---

## 日本語

### PonPon（開発中）

PonPonは、ひとりで遊べる小さなリーチ麻雀ゲームです。

C言語を少し勉強しながら、ゲームエンジンを使わずにゲームを作ってみるための実験です。raylibを使っていますが、それ以外は自分で作っています。

まだ作りかけですが、少しずつ開発を進めています。

#### ビルドと起動

MSYS2のUCRT64ツールチェーンが必要です。ビルドにはUCRT64版の `clang` を使います。

1. `make`を実行します。
2. `make run`を実行します。

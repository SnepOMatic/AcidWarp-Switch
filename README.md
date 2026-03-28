# Acid Warp for Nintendo Switch

This was hacked together for a joke in a group chat.
Don't expect this to be even remotely reasonable coding standards!

SDL3 and SDL3_image are statically linked as Switch doesn't support dynamic

Uses https://github.com/Dermochelys/acidwarp.git as the base and provides hack-ups to work.

## Building Locally

### Dependencies

DevKitPro for Nintendo Switch.
SDL3 for Switch Homebrew: https://github.com/SnepOMatic/SDL3-Switch.git
Official SDL3_image: https://github.com/libsdl-org/SDL_image.git

See [CMakeLists.txt](CMakeLists.txt) for dependency information.

### Build Steps

From the Switch folder, init the build env with CMake & Ninja:
```bash
 cmake -G Ninja -S . -DCMAKE_TOOLCHAIN_FILE=${DEVKITPRO}/cmake/Switch.cmake -B build
```

Then build & link the dependencies and app into an NRO
```bash
  cmake --build build -- -j 0
```

## License

As this is a descendent of Steven Will's `AcidWarp for Linux` which was GPL licensed, this too
is and must also be GPL licensed.  See [gpl-3.0.md](../gpl-3.0.md)

![Acid Warp logo](../logo.png)

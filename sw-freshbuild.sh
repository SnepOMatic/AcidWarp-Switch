rm -rf ./sw-build

cmake -G Ninja -S . -B sw-build -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Debug -DISLE_USE_DX5=false -DENABLE_CLANG_TIDY=false -DISLE_WERROR=true -DNINTENDO_SWITCH=true -Werror=dev \
&& sh sw-quickbuild.sh

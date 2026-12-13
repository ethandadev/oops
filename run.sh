set -e
cd "$(dirname "$0")"      # always work from the project folder
mkdir -p build            # built files go here

clang --target=aarch64-none-elf -c src/start.s -o build/start.o
clang --target=aarch64-none-elf -ffreestanding -c src/kernel.c -o build/kernel.o
clang --target=aarch64-none-elf -ffreestanding -c src/uart.c -o build/uart.o
clang --target=aarch64-none-elf -ffreestanding -c src/number.c -o build/number.o
clang --target=aarch64-none-elf -ffreestanding -c src/memory.c -o build/memory.o
ld.lld -Ttext=0x800000000 build/start.o build/kernel.o build/uart.o build/number.o build/memory.o -o build/kernel.elf
/opt/homebrew/opt/llvm/bin/llvm-objcopy -O binary build/kernel.elf build/Image
~/notvm/target/release/notvm --kernel build/Image

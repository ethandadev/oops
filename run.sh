set -e
cd "$(dirname "$0")"      # always work from the project folder
rm -rf build              # remove old builds
mkdir -p build            # built files go here

echo "===================="
echo "=> oops v0.1.0"
began=$(date +%s%N)

objects="build/start.o"

clang --target=aarch64-none-elf -c src/start.s -o build/start.o

for file in src/*.c; do
    name=$(basename "$file" .c)
    echo "   => building $name.c"
    clang --target=aarch64-none-elf -ffreestanding -c "$file" -o build/$name.o
    objects="$objects build/$name.o"
done

echo "=> linking"
ld.lld -Ttext=0x800000000 $objects -o build/kernel.elf

/opt/homebrew/opt/llvm/bin/llvm-objcopy -O binary build/kernel.elf build/Image

ended=$(date +%s%N)
echo "   => built in $(((ended-began) / 1000000))ms"

echo "===================="
echo "   => booting oops (ctrl-a then x to quit)"
~/notvm/target/release/notvm --kernel build/Image
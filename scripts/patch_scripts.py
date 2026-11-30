#!/usr/bin/env python3
import os
import sys

def patch_script_164(filepath):
    if not os.path.isfile(filepath):
        print(f"Warning: {filepath} not found, skipping script patch.")
        return False
    
    with open(filepath, 'rb') as f:
        data = bytearray(f.read())
    
    # If build/clean_2_164 exists, restore cleanly from it to ensure Script 0 and all structures are 100% pristine
    clean_path = "build/clean_2_164"
    if os.path.isfile(clean_path):
        with open(clean_path, 'rb') as cf:
            data = bytearray(cf.read())

    # Patch Receptionist friend count check at _02BE:
    # Original at 0x2c2: 11 00 0c 80 00 00 (Compare VAR_SPECIAL_RESULT, 0) -> if eq jumps to _02D7 (rejection)
    # Patched: 11 00 0c 80 ff ff (Compare VAR_SPECIAL_RESULT, 0xFFFF)
    # Since friend count is 0..32, it will never equal 0xFFFF, so it never takes the rejection jump
    # and always falls through to _0331 (enter Wi-Fi Club room).
    # Script 0 (entrance scene) is completely untouched so entering the basement never freezes.
    if data[0x2c6:0x2c8] != b'\xff\xff':
        data[0x2c6:0x2c8] = b'\xff\xff'
        print(f"Patched _02BE in {filepath}: Bypassed Wi-Fi Club friend code / friend count requirement.")
    else:
        print(f"_02BE in {filepath} is already patched.")

    with open(filepath, 'wb') as f:
        f.write(data)
    print(f"Successfully saved {filepath}.")
    return True

if __name__ == '__main__':
    targets = [
        "build/a012/2_164"
    ]
    for target in targets:
        patch_script_164(target)

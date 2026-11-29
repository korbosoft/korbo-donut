#!/usr/bin/env python3
import re
import struct
import numpy as np

ROW_LUT_SIZE = 2**16  # 8-bit left pixel (high byte) + 8-bit right pixel (low byte)
NUM_ROWS = 4
RAMP_LENGTH = 16


def get_row_signatures(font):
    codes = []
    sigs = []

    for code in range(32, 126):
        if code >= len(font):
            break

        char_data = font[code]
        # 16 bytes -> 16 rows x 8 cols bit matrix
        bits = np.unpackbits(np.array(char_data, dtype=np.uint8)).reshape(16, 8)

        # Split into 4 rows x 2 cols -> shape (4, 2)
        grid = np.zeros((NUM_ROWS, 2), dtype=np.uint8)
        for r_idx, r_block in enumerate(np.array_split(bits, NUM_ROWS, axis=0)):
            for c_idx, c_block in enumerate(np.array_split(r_block, 2, axis=1)):
                grid[r_idx, c_idx] = int(round(np.mean(c_block) * 255))

        codes.append(code)
        sigs.append(grid)

    return np.array(codes, dtype=np.uint8), np.array(sigs, dtype=np.int32)


def create_char_sig(font):
    char_sig = np.zeros((128, 4, 2), dtype=np.uint8)

    for code in range(32, 126):
        if code >= len(font):
            break

        char_data = font[code]
        bits = np.unpackbits(np.array(char_data, dtype=np.uint8)).reshape(16, 8)

        for r_idx, r_block in enumerate(np.array_split(bits, 4, axis=0)):
            for c_idx, c_block in enumerate(np.array_split(r_block, 2, axis=1)):
                char_sig[code, r_idx, c_idx] = int(round(np.mean(c_block) * 255))

    return char_sig


def create_shape_luts(codes, sigs):
    indices = np.arange(ROW_LUT_SIZE, dtype=np.int32)
    left = (indices >> 8) & 0xFF
    right = indices & 0xFF
    targets = np.stack([left, right], axis=1)  # (65536, 2)

    char_luts = np.zeros((NUM_ROWS, ROW_LUT_SIZE), dtype=np.uint8)

    for r in range(NUM_ROWS):
        # char_row_sigs shape: (C, 2)
        char_row_sigs = sigs[:, r, :]
        # Squared Euclidean distance for every (pattern, char): shape (65536, C)
        diff = targets[:, None, :] - char_row_sigs[None, :, :]
        sq_err = np.sum(diff * diff, axis=2)

        best_idx = np.argmin(sq_err, axis=1)
        char_luts[r] = codes[best_idx]

    return char_luts


if __name__ == "__main__":
    font = []

    try:
        with open("font.h", "r", encoding="cp437") as f:
            current_bytes = []
            for line in f:
                clean = re.sub(r"/\*.*?\*/", "", line)
                finds = re.findall(r"0x[0-9a-fA-F]{2}", clean)
                for h in finds:
                    current_bytes.append(int(h, 16))
                    if len(current_bytes) == 16:
                        font.append(list(current_bytes))
                        current_bytes = []

        print(f"successfully read {len(font)} characters from font. signature time")
    except FileNotFoundError:
        print("font.h not found :(")
        raise SystemExit(1)

    codes, sigs = get_row_signatures(font)
    char_sig = create_char_sig(font)
    print("font row signatures are done, making LUTs now...")

    char_luts = create_shape_luts(codes, sigs)
    print("saving LUTs...")

    for r in range(NUM_ROWS):
        row_bytes = struct.pack(f"{ROW_LUT_SIZE}B", *char_luts[r])
        with open(f"shapeLut_{r}.bin", "wb") as rf:
            rf.write(row_bytes)

    with open("charSig.bin", "wb") as sf:
        sf.write(char_sig.tobytes())

    print("saved shapeLut_0.bin..shapeLut_3.bin and charSig.bin, making character ramp...")

    densities = []
    for i in range(32, 126):
        on_pixels = sum(bin(byte).count("1") for byte in font[i])
        densities.append({"char": chr(i), "density": on_pixels})

    densities.sort(key=lambda x: x["density"])

    ramp = []
    num_chars = len(densities)
    for i in range(RAMP_LENGTH):
        index = int(i * (num_chars - 1) / (RAMP_LENGTH - 1))
        ramp.append(densities[index]["char"])

    print('const char ramp[] = "' + "".join(ramp) + '"; // generated with tools/lutgen.py')
    print("boobulation complete. Bye bye ;^)")

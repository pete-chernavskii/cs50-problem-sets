# Problem set 4: Memory

Three programs that read and write binary files: images, a memory card dump and sound.

## filter (BMP image filters)

**Task:** apply a filter to a 24-bit BMP image: grayscale, horizontal reflection, sepia, box blur and edge detection (Sobel operator).

**Files:** `filter.c` (reads and writes the BMP and chooses the filter, based on the course code), `bmp.h` (BMP structs, from the course),
`helpers.c` (my implementation of the five filters), `helpers.h`. Test images: `Car.bmp`, `Tree.bmp`, `courtyard.bmp`, `tower.bmp`.
Results are in `filtered_samples/`.

**Build and run:**

```bash
cd filter
make                                   # uses clang; with gcc: gcc -Wall -o filter filter.c helpers.c -lm
./filter -g tower.bmp tower_gray.bmp
```

| Flag | Filter | How it works |
|---|---|---|
| `-g` | grayscale | every pixel gets the average of its red, green and blue values |
| `-r` | reflect | the pixels of every row are swapped from the left to the right |
| `-s` | sepia | the standard sepia formula, values above 255 are cut to 255 |
| `-b` | blur | every pixel gets the average of the 3x3 square around it (a copy of the image is used) |
| `-e` | edges | Sobel operator (Gx and Gy kernels) for every colour, result is `sqrt(Gx^2 + Gy^2)` cut to 255 |

Only one flag is allowed. Errors: `Invalid filter` (1), `only one filter allowed` (2), wrong number of arguments (3), input file
cannot be opened (4), unsupported file format (6). Only uncompressed 24-bit BMP files are supported.

Expected output: no text, a new BMP file with the filter applied (compare it with the pictures in `filtered_samples/`).

## recover (JPEG recovery)

**Task:** a camera memory card dump (`card.raw`) contains deleted photos. Find them and save every photo as a JPEG file.

**How it works:** the card is read in blocks of 512 bytes. A block that starts with the bytes `0xff 0xd8 0xff 0xe?` is the start of a
new JPEG, so the previous file (if there is one) is closed and a new file `000.jpg`, `001.jpg`, ... is opened. All the next blocks are
written into the current file until the next start is found.

```bash
cd recover
gcc -Wall -o recover recover.c
./recover card.raw
```

Expected: 50 files `000.jpg` to `049.jpg` appear in the current folder. The files `041.jpg`, `048.jpg` and `049.jpg`
in this folder are examples of the result. Without an argument the program prints `Usage: ./recover FILE`.

## volume (change the volume of a WAV file)

**Task:** multiply every sample of a WAV file by a factor.

**How it works:** the header is copied without a change, then every 16-bit sample is read, multiplied by the factor, cut to the
range of `int16_t` (so a large factor cannot overflow) and written to the output file. Errors in the arguments, the factor and the files are checked.

```bash
cd volume
gcc -Wall -o volume volume.c -lm
./volume input.wav output.wav 2.0
```

Expected: `output.wav` has the same size as `input.wav` and is louder. A factor below 1 makes it quieter.
Do not use a very large factor, it can hurt your hearing.

**Note about the header:** `HEADER_SIZE` is 118 bytes, not the usual 44. The provided `input.wav` has an extra `LIST` chunk before the
audio data, so the audio starts at byte 118. For another WAV file without this chunk change `HEADER_SIZE` to 44.

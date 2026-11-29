"""Generate a 20-pixel-high white pixel font sprite sheet."""

import argparse
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageDraw


PIXEL_SCALE = 2
HEIGHT = 20
GAP = 2
WHITE = (255, 255, 255, 255)
TRANSPARENT = (0, 0, 0, 0)
LAYER_NAMES = {"-": "minus", ".": "dot", "°C": "degree-celsius"}
DEGREE_OUTLINE = ("011110", "100001", "100001", "100001", "100001", "011110")

GLYPHS = {
    "0": (
        "01110",
        "10001",
        "10001",
        "10001",
        "10001",
        "10001",
        "10001",
        "10001",
        "10001",
        "01110",
    ),
    "1": (
        "00100",
        "01100",
        "00100",
        "00100",
        "00100",
        "00100",
        "00100",
        "00100",
        "00100",
        "01110",
    ),
    "2": (
        "01110",
        "10001",
        "00001",
        "00001",
        "00010",
        "00100",
        "01000",
        "10000",
        "10000",
        "11111",
    ),
    "3": (
        "11110",
        "00001",
        "00001",
        "00001",
        "01110",
        "00001",
        "00001",
        "00001",
        "00001",
        "11110",
    ),
    "4": (
        "00010",
        "00110",
        "01010",
        "10010",
        "10010",
        "11111",
        "00010",
        "00010",
        "00010",
        "00010",
    ),
    "5": (
        "11111",
        "10000",
        "10000",
        "10000",
        "11110",
        "00001",
        "00001",
        "00001",
        "00001",
        "11110",
    ),
    "6": (
        "01110",
        "10000",
        "10000",
        "10000",
        "11110",
        "10001",
        "10001",
        "10001",
        "10001",
        "01110",
    ),
    "7": (
        "11111",
        "00001",
        "00010",
        "00010",
        "00100",
        "00100",
        "01000",
        "01000",
        "01000",
        "01000",
    ),
    "8": (
        "01110",
        "10001",
        "10001",
        "10001",
        "01110",
        "10001",
        "10001",
        "10001",
        "10001",
        "01110",
    ),
    "9": (
        "01110",
        "10001",
        "10001",
        "10001",
        "01111",
        "00001",
        "00001",
        "00001",
        "00001",
        "01110",
    ),
    "-": (
        "00000",
        "00000",
        "00000",
        "00000",
        "00000",
        "11111",
        "00000",
        "00000",
        "00000",
        "00000",
    ),
    ".": ("1",),
    "°C": (
        "111001110",
        "101010001",
        "111010000",
        "000010000",
        "000010000",
        "000010000",
        "000010000",
        "000010000",
        "000010001",
        "000001110",
    ),
}


def generate_font(layers_dir=None):
    glyph_widths = {
        character: len(rows[0]) * PIXEL_SCALE for character, rows in GLYPHS.items()
    }
    width = sum(glyph_widths.values()) + GAP * (len(GLYPHS) - 1)
    image = Image.new("RGBA", (width, HEIGHT), TRANSPARENT)
    draw = ImageDraw.Draw(image)
    layer_offsets = {}
    if layers_dir:
        layers_dir.mkdir(parents=True, exist_ok=True)

    x = 0
    for character, rows in GLYPHS.items():
        layer_image = (
            Image.new("RGBA", (width, HEIGHT), TRANSPARENT)
            if layers_dir
            else None
        )
        layer_draw = ImageDraw.Draw(layer_image) if layer_image else None
        y_offset = HEIGHT - len(rows) * PIXEL_SCALE if character == "." else 0
        for row, pixels in enumerate(rows):
            for column, pixel in enumerate(pixels):
                if character == "°C" and row < 3 and column < 3:
                    continue
                if pixel == "1":
                    left = x + column * PIXEL_SCALE
                    top = row * PIXEL_SCALE + y_offset - (1 if character == "-" else 0)
                    draw.rectangle(
                        (left, top, left + PIXEL_SCALE - 1, top + PIXEL_SCALE - 1),
                        fill=WHITE,
                    )
                    if layer_draw:
                        layer_draw.rectangle(
                            (left, top, left + PIXEL_SCALE - 1, top + PIXEL_SCALE - 1),
                            fill=WHITE,
                        )
        if character == "°C":
            for row, pixels in enumerate(DEGREE_OUTLINE):
                for column, pixel in enumerate(pixels):
                    if pixel == "1":
                        draw.point((x + column, row), fill=WHITE)
                        if layer_draw:
                            layer_draw.point((x + column, row), fill=WHITE)
        if layer_image:
            layer_name = LAYER_NAMES.get(character, character)
            bounds = layer_image.getchannel("A").getbbox()
            if bounds is None:
                raise ValueError(f"Glyph {character!r} has no visible pixels")
            layer_offsets[character] = bounds[:2]
            layer_image.crop(bounds).save(layers_dir / f"{layer_name}.png")
        x += glyph_widths[character] + GAP

    image.save(Path(__file__).with_suffix(".png"))
    return layer_offsets


def save_xcf(layers_dir, output_path, layer_offsets):
    image_path = Path(__file__).with_suffix(".png").resolve()
    output_path = output_path.resolve()
    commands = [
        "from gi.repository import Gimp, Gio",
        "image = Gimp.file_load(Gimp.RunMode.NONINTERACTIVE, "
        f"Gio.File.new_for_path({str(image_path)!r}))",
        "assert image is not None",
        "image.remove_layer(image.get_layers()[0])",
    ]
    for index, character in enumerate(GLYPHS):
        layer_name = LAYER_NAMES.get(character, character)
        layer_path = (layers_dir / f"{layer_name}.png").resolve()
        commands.extend(
            (
                f"layer_{index} = Gimp.file_load_layer(Gimp.RunMode.NONINTERACTIVE, "
                f"image, Gio.File.new_for_path({str(layer_path)!r}))",
                f"assert layer_{index} is not None",
                f"layer_{index}.set_name({character!r})",
                f"layer_{index}.set_offsets(*{layer_offsets[character]!r})",
                f"image.insert_layer(layer_{index}, None, {index})",
            )
        )
    commands.extend(
        (
            "assert Gimp.file_save(Gimp.RunMode.NONINTERACTIVE, image, "
            f"Gio.File.new_for_path({str(output_path)!r}))",
            "Gimp.Image.delete(image)",
        )
    )
    subprocess.run(
        (
            "gimp",
            "--no-interface",
            "--no-data",
            "--no-fonts",
            "--new-instance",
            "--batch-interpreter=python-fu-eval",
            f"--batch={'; '.join(commands)}",
            "--quit",
        ),
        check=True,
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--layers-dir",
        type=Path,
        help="also write one tightly cropped PNG layer per character",
    )
    parser.add_argument(
        "--xcf",
        type=Path,
        help="also save a separate-layer XCF using GIMP; temporary layer PNGs are used by default",
    )
    arguments = parser.parse_args()

    if arguments.xcf and not arguments.layers_dir:
        with tempfile.TemporaryDirectory(prefix="pixel-numbers-20-") as temporary_dir:
            layer_dir = Path(temporary_dir)
            layer_offsets = generate_font(layer_dir)
            save_xcf(layer_dir, arguments.xcf, layer_offsets)
    else:
        layer_offsets = generate_font(arguments.layers_dir)
        if arguments.xcf:
            save_xcf(arguments.layers_dir, arguments.xcf, layer_offsets)


if __name__ == "__main__":
    main()
"""Generate the thermometer concept at its native pixel resolution."""

from pathlib import Path

from PIL import Image, ImageDraw


WIDTH, HEIGHT = 70, 95
CENTER_X = 35
BOTTOM_TICK_Y = 68
TEMPERATURE = 25

OUTLINE = (255, 255, 255, 255)
GLASS = (30, 48, 62, 255)
LIQUID = (242, 82, 77, 255)

GLYPHS = {
    "+": ("00000", "00100", "00100", "11111", "00100", "00100", "00000"),
    "0": ("01110", "10001", "10011", "10101", "11001", "10001", "01110"),
    "1": ("00100", "01100", "00100", "00100", "00100", "00100", "01110"),
    "2": ("01110", "10001", "00001", "00010", "00100", "01000", "11111"),
    "3": ("11110", "00001", "00001", "01110", "00001", "00001", "11110"),
    "4": ("00010", "00110", "01010", "10010", "11111", "00010", "00010"),
    "5": ("11111", "10000", "10000", "11110", "00001", "00001", "11110"),
}


def draw_text(draw, text, x, y):
    for character in text:
        for row, pixels in enumerate(GLYPHS[character]):
            for column, pixel in enumerate(pixels):
                if pixel == "1":
                    draw.point((x + column, y + row), fill=OUTLINE)
        x += 6


def main():
    image = Image.new("RGBA", (WIDTH, HEIGHT), (0, 0, 0, 0))
    draw = ImageDraw.Draw(image)

    # The outer bulb is exactly 25 pixels wide and high.
    draw.ellipse((CENTER_X - 12, 70, CENTER_X + 12, 94), fill=OUTLINE)
    draw.rounded_rectangle((29, 0, 41, 82), radius=6, fill=OUTLINE)
    draw.ellipse((CENTER_X - 10, 72, CENTER_X + 10, 92), fill=GLASS)
    draw.rounded_rectangle((31, 2, 39, 82), radius=4, fill=GLASS)

    # Each degree is two pixels; the example liquid level is +25°C.
    liquid_top = BOTTOM_TICK_Y - 2 * (TEMPERATURE - 10)
    draw.ellipse((CENTER_X - 8, 74, CENTER_X + 8, 90), fill=LIQUID)
    draw.rectangle((33, liquid_top, 37, 82), fill=LIQUID)

    for temperature in range(10, 41, 5):
        y = BOTTOM_TICK_Y - 2 * (temperature - 10)
        if temperature % 10 == 0:
            draw.line((24, y, 28, y), fill=OUTLINE)
            draw_text(draw, f"+{temperature}", 3, y - 3)
        else:
            draw.line((42, y, 46, y), fill=OUTLINE)
            draw_text(draw, f"+{temperature}", 50, y - 3)

    image.save(Path(__file__).with_suffix(".png"))


if __name__ == "__main__":
    main()
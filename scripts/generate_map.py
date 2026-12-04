#!/usr/bin/env python3

import argparse
import io
import math

import requests_cache
from PIL import Image, ImageDraw, ImageFont

TILE_SIZE = 256
TILE_URL = "https://tile.openstreetmap.org/{z}/{x}/{y}.png"


def lat_lon_to_pixel(lat, lon, zoom):
    """Convert latitude/longitude to global Web Mercator pixel coordinates."""
    lat = max(-85.05112878, min(85.05112878, lat))

    scale = TILE_SIZE * (2**zoom)

    x = (lon + 180.0) / 360.0 * scale

    lat_rad = math.radians(lat)
    y = (1.0 - math.asinh(math.tan(lat_rad)) / math.pi) / 2.0 * scale

    return x, y


def generate_map(
    latitude,
    longitude,
    output="map.png",
    width=640,
    height=360,
    zoom=20,
):
    session = requests_cache.CachedSession(
        "osm_tile_cache",
        expire_after=604800,
        cache_control=True,
    )

    session.headers.update({"User-Agent": "ILE-Dashboard-Map/1.0"})

    # Global pixel position of the requested coordinates.
    center_x, center_y = lat_lon_to_pixel(latitude, longitude, zoom)

    # Image boundaries, ensuring coordinates are exactly centered.
    left = center_x - width / 2
    top = center_y - height / 2

    right = left + width
    bottom = top + height

    min_tile_x = math.floor(left / TILE_SIZE)
    min_tile_y = math.floor(top / TILE_SIZE)
    max_tile_x = math.floor((right - 1) / TILE_SIZE)
    max_tile_y = math.floor((bottom - 1) / TILE_SIZE)

    world_tiles = 2**zoom

    result = Image.new(
        "RGB",
        (width, height),
        (235, 235, 235),
    )

    # Download and compose the required map tiles.
    for ty in range(min_tile_y, max_tile_y + 1):
        if ty < 0 or ty >= world_tiles:
            continue

        for tx in range(min_tile_x, max_tile_x + 1):
            url = TILE_URL.format(
                z=zoom,
                x=tx % world_tiles,
                y=ty,
            )

            print(url)
            response = session.get(url, timeout=20)
            response.raise_for_status()

            tile = Image.open(io.BytesIO(response.content)).convert("RGB")

            x = tx * TILE_SIZE - left
            y = ty * TILE_SIZE - top

            result.paste(
                tile,
                (round(x), round(y)),
            )

    draw = ImageDraw.Draw(result)

    # Draw location marker exactly at the center.
    cx = width // 2
    cy = height // 2

    radius = 12

    draw.ellipse(
        (
            cx - radius,
            cy - radius,
            cx + radius,
            cy + radius,
        ),
        fill="#e53935",
        outline="white",
        width=3,
    )

    # Small center dot.
    draw.ellipse(
        (cx - 3, cy - 3, cx + 3, cy + 3),
        fill="white",
    )

    # OSM attribution.
    attribution = "© OpenStreetMap contributors"

    try:
        font = ImageFont.truetype("DejaVuSans.ttf", 12)
    except OSError:
        font = ImageFont.load_default()

    bbox = draw.textbbox((0, 0), attribution, font=font)
    text_width = bbox[2] - bbox[0]
    text_height = bbox[3] - bbox[1]

    padding = 6

    x = width - text_width - padding * 2 - 8
    y = height - text_height - padding * 2 - 8

    draw.rectangle(
        (
            x,
            y,
            width - 8,
            height - 8,
        ),
        fill="white",
    )

    draw.text(
        (x + padding, y + padding - bbox[1]),
        attribution,
        fill="#333333",
        font=font,
    )

    result.save(output, format="PNG", optimize=True)

    print(f"Map saved: {output}")
    print(f"Center: {latitude}, {longitude}")
    print(f"Zoom: {zoom}")
    print(f"Dimensions: {width}x{height}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()

    parser.add_argument("latitude", type=float)
    parser.add_argument("longitude", type=float)

    parser.add_argument("--output", default="map.png")
    parser.add_argument("--width", type=int, default=640)
    parser.add_argument("--height", type=int, default=360)
    parser.add_argument("--zoom", type=int, default=18)
    parser.add_argument("--title", type=str, default="ILE")

    args = parser.parse_args()

    generate_map(
        args.latitude,
        args.longitude,
        output=args.output,
        width=args.width,
        height=args.height,
        zoom=args.zoom,
    )

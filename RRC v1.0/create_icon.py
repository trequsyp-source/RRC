#!/usr/bin/env python3
"""
Create a simple icon for Rust Recoil Control application
"""
from PIL import Image, ImageDraw

# Create a 256x256 image with dark background
size = 256
img = Image.new('RGBA', (size, size), (20, 20, 25, 255))
draw = ImageDraw.Draw(img)

# Draw crosshair/reticle (blue color for recoil control theme)
center_x, center_y = size // 2, size // 2
radius = 80
line_width = 4
color = (51, 153, 255, 255)  # Blue

# Draw outer circle
draw.ellipse(
    [(center_x - radius, center_y - radius), (center_x + radius, center_y + radius)],
    outline=color,
    width=line_width
)

# Draw crosshair lines
line_length = 60
draw.line([(center_x - line_length, center_y), (center_x + line_length, center_y)], fill=color, width=line_width)
draw.line([(center_x, center_y - line_length), (center_x, center_y + line_length)], fill=color, width=line_width)

# Draw inner circle
inner_radius = 15
draw.ellipse(
    [(center_x - inner_radius, center_y - inner_radius), (center_x + inner_radius, center_y + inner_radius)],
    fill=color
)

# Draw diagonal lines for recoil compensation effect
offset = 40
draw.line([(center_x - offset, center_y - offset), (center_x + offset, center_y + offset)], fill=color, width=2)
draw.line([(center_x + offset, center_y - offset), (center_x - offset, center_y + offset)], fill=color, width=2)

# Save as ICO file
img.save('icon.ico', format='ICO', sizes=[(256, 256)])
print("Icon created successfully: icon.ico")

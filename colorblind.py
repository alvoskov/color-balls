import itertools
import numpy as np
from colorspacious import cspace_convert
from skimage.color import rgb2lab, deltaE_ciede2000

palette = {
    "Black": (0, 0, 0), "White": (255, 255, 255), "Yellow": (240, 228, 66),
    "Blue": (0, 68, 187), "Cyan": (51, 187, 238), "Red": (204, 51, 17),
    "Teal": (0, 120, 105), "Magenta": (255, 90, 150),
}

#palette = {
#    "Black" : (0, 0, 0), "Green" : (0, 170, 0), "Yellow" : (255, 255, 85),
#    "LightRed" : (255, 85, 85), "LightBlue" : (85, 85, 255), "LightCyan" : (85, 255, 255),
#    "Magenta" : (170, 0, 170), "LightGray" : (170, 170, 170)
#}

def simulate(rgb, cvd_type, severity=100):
    space = {"name": "sRGB1+CVD", "cvd_type": cvd_type, "severity": severity}
    out = cspace_convert(np.array(rgb) / 255.0, space, "sRGB1")
    return np.clip(out, 0, 1)

def pair_distances(pal, cvd_type=None):
    labs = {}
    for name, rgb in pal.items():
        c = simulate(rgb, cvd_type) if cvd_type else np.array(rgb) / 255.0
        labs[name] = rgb2lab(c.reshape(1, 1, 3))[0, 0]
    return sorted(
        (float(deltaE_ciede2000(labs[a], labs[b])), a, b)
        for a, b in itertools.combinations(pal, 2)
    )

for mode in (None, "protanomaly", "deuteranomaly", "tritanomaly"):
    d = pair_distances(palette, mode)
    print(mode or "normal", [(round(x, 1), a, b) for x, a, b in d[:3]])

"""Generate the original, royalty-free pixel cues used by the tutorial."""

import math
import random
import struct
import wave
from pathlib import Path

RATE = 22050
OUT = Path(__file__).resolve().parents[1] / "Sounds"
OUT.mkdir(exist_ok=True)


def write(name, duration, voice):
    noise = random.Random(127)
    samples = []
    for index in range(int(RATE * duration)):
        t = index / RATE
        fade = min(1.0, t / 0.008, (duration - t) / 0.04)
        value = voice(t, duration, noise) * max(0.0, fade)
        samples.append(struct.pack("<h", int(max(-1, min(1, value)) * 22000)))
    with wave.open(str(OUT / name), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(RATE)
        output.writeframes(b"".join(samples))


def square(frequency, t):
    return 1.0 if math.sin(2 * math.pi * frequency * t) >= 0 else -1.0


write("tutorial_move.wav", 0.09,
      lambda t, d, n: 0.23 * square(430 - 150 * t / d, t))
write("tutorial_rotate.wav", 0.16,
      lambda t, d, n: 0.19 * square(380 + 420 * t / d, t) +
                      0.08 * math.sin(2 * math.pi * 760 * t))
write("tutorial_hold.wav", 0.18,
      lambda t, d, n: 0.18 * square(600 if t < d / 2 else 450, t))
write("tutorial_drop.wav", 0.30,
      lambda t, d, n: 0.22 * square(850 - 650 * t / d, t) +
                      0.07 * n.uniform(-1, 1) * (1 - t / d))
write("tutorial_clear.wav", 0.33,
      lambda t, d, n: 0.17 * square(440 + 440 * int(t / 0.082), t) +
                      0.07 * math.sin(2 * math.pi * 880 * t))
write("tutorial_reward.wav", 0.42,
      lambda t, d, n: 0.13 * square([523, 659, 784, 1047][min(3, int(t / 0.105))], t) +
                      0.10 * math.sin(2 * math.pi * 1568 * t))

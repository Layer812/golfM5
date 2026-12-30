# BALL'S EYE GOLF — golfM5

[English](README.md) | [日本語](README_JA.md) | [简体中文](README_ZH.md)

A first-person golf game for the **M5Stack StopWatch**. Play from the **ball's point of view** and experience each shot, bounce, roll, and drop on a round AMOLED display.

<img src="66e16480-e4b8-441a-9c59-ccfb17013c2e.png" width="240" alt="BALL'S EYE GOLF prototype screenshot"> <img src="622858ee-cdf8-4766-8c43-83b52ee1f9a4.png" width="240" alt="BALL'S EYE GOLF prototype screenshot">

*Prototype images; the appearance of the final game may differ.*

## Play the Game

- [Install with M5Stack WebBurner](https://burner.m5stack.com/WQ7ULB)
- M5Burner share code: `K6QLhtHT8JSs3j9S`

The swipe and HUD improvements from [PR #1](https://github.com/Layer812/golfM5/pull/1), contributed by [@nongxl](https://github.com/nongxl), were tested on a physical StopWatch on 2026-12-30 and accepted into main. The maintainer found the swipe controls comfortable and the screen easier to read, with no issues in the reported play test. The published WebBurner/M5Burner image has not been updated as part of this source integration.

## Features

- **Nine-hole tournament** featuring fairways, trees, bunkers, ponds, ravines, and doglegs
- **Courses from 76 to 480 metres**, with a scorecard showing par, strokes, and cumulative results
- **Long-drive challenge**: try three balls and aim for your greatest distance
- Ball-eye perspective with wind, flight, bouncing, rolling, and adjustable shot impact
- First-person water and ravine drop sequences, followed by penalty recovery
- Distinct striking sounds for the driver, spoon, and putter
- **AUTO CUP ON/OFF** to choose automatic hole-facing or manual aiming

## Controls

| Control | Action |
| --- | --- |
| Right physical button | Take a shot |
| Left physical button | Open or close the settings menu |
| Swipe left/right on screen | Adjust aim direction |
| Drag the bottom IMPACT circle | Adjust the left/right impact point (magnified live preview appears at center) |
| Tap or press a physical button after completing a hole | Proceed to the next hole or start a new round |

Settings include **TOURNAMENT 9H**, **DRACON 3 BALLS**, **AIM SPEED**, **AUTO CUP**, **SOUND**, and **VIBRATION**.

## License

The original **BALL'S EYE GOLF source code** is released under the **[MIT License](LICENSE)**. Copyright (c) 2026 Layer812.

Third-party libraries and development tools retain their own licenses. Screenshots and audio previews in this repository are presentation assets and are **not included in the MIT source-code license** unless separately stated.

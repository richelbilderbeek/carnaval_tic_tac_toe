#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show an empty board. Then, each click on a place
must put a beer there, and nowhere else.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

START_TIMEOUT_SECS = 60
# How well the image of the beer is recognized, at most 1.0
MIN_MATCH = 0.9
# Where the beers are, see game_dialog.ui
COLUMNS = (9, 54, 99)
ROWS = (9, 117, 225)
BEER_SIZE = (39, 102)
# In pixels, as a screenshot of an element can be a bit bigger
MARGIN = 3


def main():
    url = sys.argv[1]
    # Without the ends of the can, as its corners are transparent
    beer = cv2.imread("beer.png")[11:91, 3:36]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 900})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def get_place(shot, place):
            x, y = place
            return shot[max(0, y - MARGIN):y + BEER_SIZE[1] + MARGIN,
                        max(0, x - MARGIN):x + BEER_SIZE[0] + MARGIN]

        def has_beer(shot, place):
            found = cv2.matchTemplate(get_place(shot, place), beer,
                                      cv2.TM_CCOEFF_NORMED)
            return bool(found.max() > MIN_MATCH)

        def is_board(shot):
            """Has the board black lines?"""
            black = shot.max(axis=2) < 80
            n_columns = (black.mean(axis=0) > 0.8).sum()
            n_rows = (black.mean(axis=1) > 0.8).sum()
            return n_columns == 2 and n_rows == 2

        places = [(x, y) for y in ROWS for x in COLUMNS]

        print("Waiting for the game to show up")
        deadline = time.time() + START_TIMEOUT_SECS
        while time.time() < deadline and not is_board(screenshot()):
            time.sleep(0.5)
        shot = screenshot()
        assert is_board(shot), "No board to be seen"
        assert not any(has_beer(shot, p) for p in places), "Board not empty"

        for i, (x, y) in enumerate(places):
            print(f"Clicking on place {i + 1}")
            frame.click(position={"x": x + 20, "y": y + 50})
            time.sleep(0.5)
            shot = screenshot()
            beers = [has_beer(shot, p) for p in places]
            assert beers == [j <= i for j in range(9)], beers
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()

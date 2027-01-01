<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Carnaval Tic-Tac-Toe.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L202) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L210) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L219) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L228) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L242) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L255) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L264) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L274) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L289) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L314) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Carnaval Tic-Tac-Toe is a carnaval-friendly version of tic-tac-toe, for two players | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L340) |
| R2.2 | The goal of a player is to get three in a row, either horizontally, vertically or diagonally | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L347) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L353) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](carnaval_tic_tac_toe.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with an empty board of 3 x 3 places | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L365) |
| R3.2 | A click on a place puts a beer there, and nowhere else | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L381) |
| R3.3 | A beer stays: clicking on it again changes nothing | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L392) |
| R3.4 | Both players have the same symbol. This is to make the game realistic: during carnaval, you also have to remember which beer is yours | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L408), [2](carnaval_tic_tac_toe.png) |
| R3.5 | The game does not detect three in a row. This is to make the game fun: the players have to decide who won | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L418) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The board has black lines between its places | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L433), [2](carnaval_tic_tac_toe.png) |
| R4.2 | The window has a fixed size of 147 x 336 pixels, in which the board just fits | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L450) |
| R4.3 | The desktop version plays music, again and again. The browser version is silent | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L460) |
| R4.4 | The image of the beer is AI generated, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L471), [2](carnaval_tic_tac_toe.png) |
| R4.5 | The music is AI generated, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L479) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/carnaval_tic_tac_toe> | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L485) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L491) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L497) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L504) |
| R5.5 | Carnaval Tic-Tac-Toe has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L511) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L530) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L544) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L551) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L558) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/carnaval-tic-tac-toe) | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L565) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L571) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L578) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L586) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L593) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L599) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L605) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L611) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L617) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L623) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L629) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L640) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L648) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L655) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L662) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L670) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L677), [2](carnaval_tic_tac_toe.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/blob/main/carnaval_tic_tac_toe_test.cpp#L694), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/carnaval_tic_tac_toe/issues/6) |

<!-- markdownlint-enable MD013 -->

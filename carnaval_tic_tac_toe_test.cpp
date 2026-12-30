// The test of each requirement of Carnaval Tic-Tac-Toe, see docs/requirements.md
#include <QtTest>

#include <map>
#include <set>
#include <stdexcept>
#include <vector>

#include <QDir>
#include <QFile>
#include <QLabel>
#include <QPixmap>
#include <QRegularExpression>

#include "game_dialog.h"

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("carnaval_tic_tac_toe_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "carnaval_tic_tac_toe_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

/// The places on the board: top left, top middle, etcetera
const std::vector<QString> places{
  "beer_tl", "beer_tm", "beer_tr", "beer_ml", "beer_mm", "beer_mr", "beer_bl", "beer_bm", "beer_br"
};

QLabel& get_beer(const game_dialog& d, const QString& place)
{
  return *d.findChild<QLabel*>(place);
}

/// The places that have a beer
std::set<QString> get_beers(const game_dialog& d)
{
  std::set<QString> beers;
  for (const QString& place: places)
  {
    if (!get_beer(d, place).isHidden()) beers.insert(place);
  }
  return beers;
}

/// Click on a place on the board, also when it has no beer yet
void click(game_dialog& d, const QString& place)
{
  QTest::mouseClick(&d, Qt::LeftButton, {}, get_beer(d, place).geometry().center());
}

QImage get_beer_image() { return QImage(":/beer.png").convertToFormat(QImage::Format_ARGB32); }

} // namespace

class carnaval_tic_tac_toe_test : public QObject
{
  Q_OBJECT

private slots:

  void window_can_be_shown()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
  }

  void window_responds_to_clicks()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    const int n{8};
    for (int x = 0; x != n; ++x)
    {
      for (int y = 0; y != n; ++y)
      {
        const QPoint p(
          (x * w.width()) / n + w.width() / (2 * n),
          (y * w.height()) / n + w.height() / (2 * n)
        );
        QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, p);
      }
    }
    QTest::qWait(100);
    QVERIFY(w.isVisible());
  }

  void window_responds_to_keys()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    const std::vector<Qt::Key> keys = {
      Qt::Key_Left,
      Qt::Key_Right,
      Qt::Key_Up,
      Qt::Key_Down,
      Qt::Key_Space,
      Qt::Key_Return,
      Qt::Key_W,
      Qt::Key_A,
      Qt::Key_S,
      Qt::Key_D
    };
    for (int i = 0; i != 3; ++i)
    {
      for (const auto key: keys)
      {
        QTest::keyClick(&w, key);
        QTest::qWait(10);
      }
    }
    QVERIFY(w.isVisible());
  }

  void game_runs_for_a_while()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    QTest::qWait(2000);
    QVERIFY(w.isVisible());
  }

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/carnaval_tic_tac_toe/(blob/main/carnaval_tic_tac_toe_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Carnaval Tic-Tac-Toe is a carnaval-friendly version of tic-tac-toe, for two players
  void game_is_carnaval_friendly()
  {
    QVERIFY(read("docs/README.md").contains("Carnaval Tic-Tac-Toe is a carnaval-friendly version of tic-tac-toe"));
    QVERIFY(read("docs/manual.md").contains("two-player game"));
  }

  /// Tests R2.2: The goal of a player is to get three in a row
  void goal_is_three_in_a_row()
  {
    QVERIFY(read("docs/manual.md").contains("Get three in a row (either horizontally, vertically or diagonally)"));
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_by_clicking()
  {
    game_dialog d;
    d.show();
    for (const Qt::Key key: { Qt::Key_Space, Qt::Key_Return, Qt::Key_5 }) QTest::keyClick(&d, key);
    QTest::mouseMove(&d, d.rect().center());
    QVERIFY(get_beers(d).empty());
    click(d, "beer_mm");
    QVERIFY(!get_beers(d).empty());
  }

  /// Tests R3.1: The game starts with an empty board of 3 x 3 places
  void game_starts_with_an_empty_board()
  {
    const game_dialog d;
    QVERIFY(get_beers(d).empty());
    std::set<int> columns;
    std::set<int> rows;
    for (const QString& place: places)
    {
      columns.insert(get_beer(d, place).x());
      rows.insert(get_beer(d, place).y());
    }
    QCOMPARE(columns.size(), std::size_t(3));
    QCOMPARE(rows.size(), std::size_t(3));
  }

  /// Tests R3.2: A click on a place puts a beer there, and nowhere else
  void click_puts_a_beer()
  {
    for (const QString& place: places)
    {
      game_dialog d;
      click(d, place);
      QCOMPARE(get_beers(d), std::set<QString>{place});
    }
  }

  /// Tests R3.3: A beer stays: clicking on it again changes nothing
  void beer_stays()
  {
    game_dialog d;
    std::set<QString> expected;
    for (const QString& place: places)
    {
      expected.insert(place);
      for (int i = 0; i != 3; ++i)
      {
        click(d, place);
        QCOMPARE(get_beers(d), expected);
      }
    }
  }

  /// Tests R3.4: Both players have the same symbol
  void players_have_the_same_symbol()
  {
    game_dialog d;
    click(d, "beer_tl");
    click(d, "beer_mm");
    const QImage first{get_beer(d, "beer_tl").grab().toImage()};
    QCOMPARE(get_beer(d, "beer_mm").grab().toImage(), first);
  }

  /// Tests R3.5: The game does not detect three in a row
  void game_does_not_detect_three_in_a_row()
  {
    game_dialog d;
    d.show();
    const QString title{d.windowTitle()};
    for (const QString place: { "beer_tl", "beer_tm", "beer_tr" }) click(d, place);
    QVERIFY(d.isVisible());
    QCOMPARE(d.windowTitle(), title);
    QCOMPARE(QApplication::topLevelWidgets().count(&d), 1);
    // The game goes on
    click(d, "beer_br");
    QCOMPARE(get_beers(d).size(), std::size_t(4));
  }

  /// Tests R4.1: The board has black lines between its places
  void board_has_lines()
  {
    game_dialog d;
    const QImage image{d.grab().toImage()};
    const auto is_dark = [&image](const int x, const int y) { return image.pixelColor(x, y).lightness() < 50; };
    // Go through the middle of the places
    std::vector<int> columns;
    for (int x = 0; x != image.width(); ++x) if (is_dark(x, 60)) columns.push_back(x);
    std::vector<int> rows;
    for (int y = 0; y != image.height(); ++y) if (is_dark(28, y)) rows.push_back(y);
    QCOMPARE(columns.size(), std::size_t(2));
    QCOMPARE(rows.size(), std::size_t(2));
    QVERIFY(columns[0] > 47 && columns[0] < 54 && columns[1] > 92 && columns[1] < 99);
    QVERIFY(rows[0] > 110 && rows[0] < 117 && rows[1] > 218 && rows[1] < 225);
  }

  /// Tests R4.2: The window has a fixed size of 147 x 336 pixels, in which the board just fits
  void window_has_a_fixed_size()
  {
    const game_dialog d;
    QCOMPARE(d.minimumSize(), QSize(147, 336));
    QCOMPARE(d.maximumSize(), QSize(147, 336));
    for (const QString& place: places) QVERIFY(d.rect().contains(get_beer(d, place).geometry()));
    QVERIFY(read("docs/play.md").contains("width=\"147\" height=\"336\""));
  }

  /// Tests R4.3: The desktop version plays music, again and again. The browser version is silent
  void desktop_version_plays_music()
  {
    QVERIFY(QFile::exists(":/carnaval_tic_tac_toe.ogg"));
    const QString code{read("main.cpp")};
    QVERIFY(code.contains("music_player.setSource(QUrl(\"qrc:/carnaval_tic_tac_toe.ogg\"));"));
    QVERIFY(code.contains("music_player.setLoops(QMediaPlayer::Infinite);"));
    QVERIFY(code.contains("music_player.play();"));
    QVERIFY(read("carnaval_tic_tac_toe.pro").contains("!wasm {\n    QT += multimedia"));
  }

  /// Tests R4.4: The image of the beer is AI generated
  void beer_is_ai_generated()
  {
    // 'beer.png' is made from this file
    QVERIFY(read("beer.svg").contains("drawn by the AI Claude for Carnaval Tic-Tac-Toe"));
    QCOMPARE(get_beer_image().size(), QSize(39, 102));
  }

  /// Tests R4.5: The music is AI generated
  void music_is_ai_generated()
  {
    QVERIFY(read("README.md").contains("|Music, generated by Gemini Notebook"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/carnaval_tic_tac_toe>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/carnaval_tic_tac_toe\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("carnaval_tic_tac_toe.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Carnaval Tic-Tac-Toe has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("carnaval_tic_tac_toe_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/carnaval_tic_tac_toe.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/carnaval-tic-tac-toe"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/carnaval_tic_tac_toe/carnaval_tic_tac_toe.deb"));
    QVERIFY(read("debian/control").contains("Package: carnaval-tic-tac-toe"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: carnaval_tic_tac_toe_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 carnaval_tic_tac_toe.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./carnaval_tic_tac_toe_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/carnaval_tic_tac_toe.css\""));
    const QString style{read("docs/stylesheets/carnaval_tic_tac_toe.css")};
    QVERIFY(style.contains("url(\"../beer.png\")"));
    QVERIFY(read_bytes("docs/beer.png") == read_bytes("beer.png"));
    // The black lines of the board
    QVERIFY(style.contains("solid #000"));
  }
};

QTEST_MAIN(carnaval_tic_tac_toe_test)
#include "carnaval_tic_tac_toe_test.moc"

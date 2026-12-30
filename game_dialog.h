#ifndef GAME_DIALOG_H
#define GAME_DIALOG_H

#include <memory>
#include <QDialog>

namespace Ui {
  class game_dialog;
}

class game_dialog : public QDialog
{
  Q_OBJECT

public:
  explicit game_dialog(QWidget *parent = 0);
  ~game_dialog();

private:
  std::unique_ptr<Ui::game_dialog> ui;

  void mousePressEvent(QMouseEvent *event);
};

#endif // GAME_DIALOG_H

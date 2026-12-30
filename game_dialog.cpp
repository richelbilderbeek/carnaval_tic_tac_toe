#include "game_dialog.h"
#include "ui_game_dialog.h"
#include <QMouseEvent>

game_dialog::game_dialog(QWidget *parent) :
  QDialog(parent),
  ui(std::make_unique<Ui::game_dialog>())
{
  ui->setupUi(this);

  ui->beer_bl->setVisible(false);
  ui->beer_bm->setVisible(false);
  ui->beer_br->setVisible(false);
  ui->beer_ml->setVisible(false);
  ui->beer_mm->setVisible(false);
  ui->beer_mr->setVisible(false);
  ui->beer_tl->setVisible(false);
  ui->beer_tm->setVisible(false);
  ui->beer_tr->setVisible(false);
}

//Defined here, as only here the complete type of the user interface is known
game_dialog::~game_dialog() = default;

void game_dialog::mousePressEvent(QMouseEvent *event)
{
  const QPointF click = event->position();
  if (click.x() < this->width() / 3)
  {
    if (click.y() < this->height() / 3)
    {
      ui->beer_tl->setVisible(true);
    }
    else if (click.y() < 2 * this->height() / 3)
    {
      ui->beer_ml->setVisible(true);
    }
    else
    {
      ui->beer_bl->setVisible(true);
    }
  }
  else if (click.x() < 2 * this->width() / 3)
  {
    if (click.y() < this->height() / 3)
    {
      ui->beer_tm->setVisible(true);
    }
    else if (click.y() < 2 * this->height() / 3)
    {
      ui->beer_mm->setVisible(true);
    }
    else
    {
      ui->beer_bm->setVisible(true);
    }
  }
  else
  {
    if (click.y() < this->height() / 3)
    {
      ui->beer_tr->setVisible(true);
    }
    else if (click.y() < 2 * this->height() / 3)
    {
      ui->beer_mr->setVisible(true);
    }
    else
    {
      ui->beer_br->setVisible(true);
    }
  }
}

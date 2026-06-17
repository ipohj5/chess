#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include "chess.hh"

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QLayout>


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handle_square_click(int row, int col);

    void restart_game();

private:
    Ui::MainWindow *ui;
    Chess chess_;
    Coord selected_piece_;
    bool piece_selected_;

    void update_board();
    void highlight_moves(std::set<Coord> const& moves);
    void clear_highlights();
    QPushButton* find_button_for_square(int row, int col);


};

#endif // MAINWINDOW_HH

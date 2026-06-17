#include "mainwindow.hh"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow), piece_selected_(false)
{
    ui->setupUi(this);

    // Asetetaan layout shakkilaudalle.
    if (!ui->boardPlaceholder->layout()) {
        QGridLayout* gridLayout = new QGridLayout(ui->boardPlaceholder);
        gridLayout->setSpacing(0);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        ui->boardPlaceholder->setLayout(gridLayout);
    }

    // Alustetaan pelilauta.
    chess_.start_game(WHITE);
    update_board();

    connect(ui->restartButton, &QPushButton::clicked, this, &MainWindow::restart_game);
    connect(ui->quitButton, &QPushButton::clicked, this, &MainWindow::close);


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handle_square_click(int row, int col)
{
    auto piece = chess_.get_board().get_piece_at(row, col);
    if (piece_selected_) {
        // Yritetään siirtää valittua nappulaa
        if (chess_.make_move(chess_.get_board().get_piece_at(selected_piece_), {row, col})) {
            piece_selected_ = false;
            update_board();
        } else {
            piece_selected_ = false;
            update_board();
        }
    } else {
        // Valitaan nappula.
        if (piece && piece->get_color() == chess_.get_current_turn()) {
            selected_piece_ = {row, col};
            piece_selected_ = true;
            clear_highlights();
            highlight_moves(piece->get_allowed_moves(chess_.get_board()));
        }
    }
}

void MainWindow::restart_game()
{
    // Aloitetaan peli alusta.
    chess_.start_game(WHITE);
    piece_selected_ = false;
    update_board();
}

void MainWindow::update_board()
{
    // Poistetaan vanhat widgetit layoutista.
    QLayoutItem* child;
    QGridLayout* layout = qobject_cast<QGridLayout*>(ui->boardPlaceholder->layout());
    while ((child = ui->boardPlaceholder->layout()->takeAt(0))) {
        delete child->widget();
        delete child;
    }

    // Luodaan uusi QGridLayout.
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);

    // Haetaan pelilauta.
    ChessBoard board = chess_.get_board();

    // Käydään läpi kaikki ruudut yksi kerrallaan.
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            // Luodaan uusi nappula-painike
            QPushButton* button = new QPushButton(this);
            button->setFixedSize(64, 64);
            button->setProperty("row", row);
            button->setProperty("col", col);

            auto piece = board.get_piece_at(row, col);

            // Haetaan pelinappuloiden kuvat.
            QString filename = ":pieces/";
            QString square_color = ((row + col) % 2 == 0) ? "wt" : "bl";

            // Jos ruudussa on nappula, asetaan siihen kuva nappulasta.
            // Jos ei ole, asetetaan siihen kuva tyhjästä ruudusta.
            if (piece) {
                if (piece->get_color() == WHITE)
                    filename += "wt";
                else
                    filename += "bl";

                string name = piece->get_name();
                filename += "-" + QString::fromStdString(name) + "-on-"
                            + square_color + ".png";
            } else {
                filename += "empty-" + square_color + ".png";
            }

            // Ladataan kuva ja asetetaan se painikkeeseen.
            QPixmap picture;
            picture.load(filename);
            QIcon ButtonIcon(picture);
            button->setIcon(ButtonIcon);
            button->setIconSize(QSize(50, 50));

            // Lisätään nappula layoutiin.
            layout->addWidget(button, row, col);

            // Yhdistetään nappulan klikkauksen tapahtuma
            connect(button, &QPushButton::clicked, this, [=]() {
                handle_square_click(row, col);
            });
        }
    }

    // Päivitetään infoteksti
    if (chess_.get_game_state() == IN_PROGRESS) {
        QString turn_text = chess_.get_current_turn() == WHITE ? "White's turn" : "Black's turn";
        ui->infoLabel->setText(turn_text);
    } else if (chess_.get_game_state() == WHITE_WIN) {
        ui->infoLabel->setText("White won!");
    } else if (chess_.get_game_state() == BLACK_WIN) {
        ui->infoLabel->setText("Black won!");
    }
}

void MainWindow::highlight_moves(const std::set<Coord> &moves)
{
    // Mennään läpi kaikki ruudut, joihin voi liikkua.
    for (const Coord& move : moves) {
        // Etsitään nappula annetusta ruudusta.
        QPushButton* button = find_button_for_square(move.row, move.col);
        if (button) {
            // Vaihdetaan ruudun taustaväri punaiseksi.
            button->setStyleSheet("background-color: rgba(255, 0, 0, 100);");
        }
     }

}

void MainWindow::clear_highlights()
{
    // Poistetaan punainen taustaväri ruuduista.
    for (auto button : ui->boardPlaceholder->findChildren<QPushButton*>()) {
        button->setStyleSheet("");
    }
}

QPushButton *MainWindow::find_button_for_square(int row, int col)
{
    // Käydään kaikki ruudut läpi ja etsitään haluttu painike.
    for (auto button : ui->boardPlaceholder->findChildren<QPushButton*>()) {
        if (button->property("row").toInt() == row && button->property("col").toInt() == col) {
            return button;
        }
    }
    return nullptr;

}


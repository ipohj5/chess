/* Shakki
 * Ohjelma toteuttaa shakki-pelin. Graafisena käyttöliittymä on 8x8 kokoinen shakkilauta,
 * infoteksti sekä lopetus- ja uusi peli-painikkeet. Ensin ohjelma alustaa
 * shakkilaudan, jossa valkoiset nappulat ovat ylhäällä ja musta alhaalla.
 * Sen jälkeen shakkinappuloita voidaan siirtää vuorotellen pelaajien kesken.
 * Graafinen käyttöliittymä päivittyy jokaisen pelisiirron jälkeen. Peli
 * noudattaa shakin pelisääntöjä, jotka on kirjattu käyttöohjeessa.
 * */



#include "mainwindow.hh"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}

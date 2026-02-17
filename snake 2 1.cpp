#include<iostream>
#include<vector>
#include<conio.h>
#include<windows.h>
#include<algorithm>
#include<time.h>

#define ROZMIAR cout << v.size() << endl
#define POKAZ cout << endl ; for(int liczba : v) cout << liczba << " ";

using namespace std;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);


const char SQ = 254;
const char RAMA = 219;

struct segment
{
    int x;
    int y;
};

vector <segment> wonsz;
segment owoc;
segment bomba;

// Funkcja do ustawiania kursora w danej pozycji w konsoli
void gotoxy(int x, int y){

    _COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(hConsole, pos);
}
// Funkcja do ukrywania lub pokazywania kursora
void ShowConsoleCursor(bool showFlag){
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = showFlag;
    SetConsoleCursorInfo(out, &cursorInfo);
}


string kolor[16] = {"black","blue","green","light blue","red","purple","yellow","white","gray","other light blue","light green","cyan","pink","magenta","sand","white but different"}; //19 max len
int pozycja_RGB = 1;
int difficulty = 1;
int rozmiar = 20;
bool start = true;

int licz_ilosc_danego_segmentu_w_wezu(segment elem){
    int ilosc = 0;
    for(segment i : wonsz) if(i.x == elem.x && i.y == elem.y) ilosc++;
    return ilosc;
}


void pokaz_startup_screen(){
    cout <<
    "      	  ######	## 	##	  ######	##	##	  ########" << endl <<
    "	##	##	####    ##	##      ##	##    ##	##" << endl <<
    "	##		##  ##	##	##      ##	##  ##		##" << endl <<
    "	  ######	##  ##  ##	##########	####		  ########" << endl <<
    "	        ##	##  ##  ##	##      ##	##  ##		##" << endl <<
    "	##      ##	##    ####	##      ##	##    ##	##" << endl <<
    "	  ######  	##      ## 	##      ##	##	##	  ########" << endl <<
    endl
    << endl
    << endl <<
    "			               colour: "; SetConsoleTextAttribute(hConsole, pozycja_RGB); cout << "blue"; SetConsoleTextAttribute(hConsole, 7); cout << endl <<
    "                                   difficulty: easy" << endl <<
    "			                 size: 20" << endl <<
    endl
    << endl <<
    "                                         S T A R T";
}

void zmien_opcje_start_exit(){
    start = !start;
    if(start){
        gotoxy(41,15); cout << "S T A R T";
    }
    else{
        gotoxy(41,15); cout << " E X I T ";
    }
}

void pokaz_difficulty(){
    switch(difficulty){
        case 1:
            gotoxy(47,11); cout << "easy  ";
            break;

        case 2:
            gotoxy(47,11); cout << "medium";
            break;

        case 3:
            gotoxy(47,11); cout << "hard  ";
            break;
    }
}

void pokaz_RGB(){
    gotoxy(47,10);
    cout << "                   ";
    SetConsoleTextAttribute(hConsole, pozycja_RGB);
    gotoxy(47,10);
    cout << kolor[pozycja_RGB];
    SetConsoleTextAttribute(hConsole, 7);
}

void pokaz_rozmiar(){
    gotoxy(47,12);
    cout << rozmiar;
}

void pokaz_wskaznik(int pozycja){
    gotoxy(30,10); cout << "  ";
    gotoxy(30,11); cout << "  ";
    gotoxy(30,12); cout << "  ";
    gotoxy(30,15); cout << "  ";
    switch(pozycja){
        case 1:
            gotoxy(30,10);
            cout << "->";
            break;
        case 2:
            gotoxy(30,11);
            cout << "->";
            break;
        case 3:
            gotoxy(30,12);
            cout << "->";
            break;
        case 4:
            gotoxy(30,15);
            cout << "->";
            break;
    }
}

void obsluga_menu_glownego(){
    int pozycja = 1;

    pokaz_wskaznik(pozycja);

    while(true){
        if(kbhit()){
            int klawisz = getch();

            if(klawisz == 224){

                int strzalka = getch();
                if(strzalka == 72 && pozycja!=1){ pozycja -= 1; pokaz_wskaznik(pozycja);} //gora
                if(strzalka == 80 && pozycja!=4){ pozycja += 1; pokaz_wskaznik(pozycja);} //dol


                switch(pozycja){
                    case 1:
                        if(strzalka == 75 && pozycja_RGB != 0) pozycja_RGB -= 1; //lewo
                        if(strzalka == 77 && pozycja_RGB != 15) pozycja_RGB += 1; //prawo
                        break;

                    case 2:
                        if(strzalka == 75 && difficulty != 1) difficulty -= 1; //lewo
                        if(strzalka == 77 && difficulty != 3) difficulty += 1; //prawo
                        break;

                    case 3:
                        if(strzalka == 75 && rozmiar != 20) rozmiar -= 2; //lewo
                        if(strzalka == 77 && rozmiar != 54) rozmiar += 2; //prawo
                        break;

                    case 4:
                        if(strzalka == 75 || strzalka == 77) zmien_opcje_start_exit();
                        break;
                }

            }

            pokaz_RGB();
            pokaz_rozmiar();
            pokaz_difficulty();


            if(klawisz == 13 && pozycja == 4) break;
            if(klawisz == 27){start = false; break;}
        }
        //Sleep(100);
    }
}


void czysc_ekran(){
    for(int i = 0; i<42; i++){
        gotoxy(0,i);
        for(int j=0; j<83; j++)
            cout << " ";
    }
}

void pokaz_plansze(){
    int L = 45-rozmiar/2;
    int R = L+rozmiar;
    gotoxy(L,3);
    for(int i = 0; i<rozmiar; i++){
        cout << RAMA;
    }
    for(int i = 3; i<(rozmiar)+4; i++){
        gotoxy(L,i);
        cout << RAMA;
        gotoxy(R,i);
        cout << RAMA;
    }
    gotoxy(L,3+(rozmiar));
    for(int i = 0; i<rozmiar; i++){
        cout << RAMA;
    }
}


void generuj_owoce(int typ = 1){
    vector <segment> pole_na_owoce;

    //wypelnaimy listę wszystkich pól współrzędnymi z pominięciem pól węża lub owoców
    for(int i = 4; i<3+rozmiar; i++){
        for(int j = 46-rozmiar/2; j<44+rozmiar/2; j++){
            segment elem;
            elem.x = j; elem.y = i;
            if(licz_ilosc_danego_segmentu_w_wezu(elem)==0 || licz_ilosc_danego_segmentu_w_wezu(owoc)==0 || licz_ilosc_danego_segmentu_w_wezu(bomba)==0)
                pole_na_owoce.push_back({j,i});
        }
    }

    int rozm = pole_na_owoce.size();

    if(typ == 1){
        //losujemy element listy ze wspolrzednymi owoca
        owoc = pole_na_owoce[rand()%rozm];

        //wypisz
        gotoxy(owoc.x,owoc.y);
        SetConsoleTextAttribute(hConsole, 4);
        cout << "@";
        SetConsoleTextAttribute(hConsole, 7);
    }
    if(typ == 2){
        //losujemy element listy ze wspolrzednymi owoca
        bomba = pole_na_owoce[rand()%rozm];

        //wypisz
        gotoxy(bomba.x,bomba.y);
        SetConsoleTextAttribute(hConsole, 8);
        cout << SQ;
        SetConsoleTextAttribute(hConsole, 7);
    }
}

void efekt_zakonczenia(){
    for(int i = 0; i<50; i++){
        for(int i = 3; i<3+rozmiar; i++){
            for(int j = 45-rozmiar/2; j<45+rozmiar/2; j++){
                gotoxy(j,i);
                SetConsoleTextAttribute(hConsole, rand()%255);
                cout << SQ;
            }
        }
    Sleep(25);
    }
}

bool warunki_zakonczenia(){
    bool czy_koniec = false;
    if(wonsz[wonsz.size()-1].x <= (45-rozmiar/2)) czy_koniec = true;
    if(wonsz[wonsz.size()-1].x >= (45+rozmiar/2)) czy_koniec = true;
    if(wonsz[wonsz.size()-1].y <= 3) czy_koniec = true;
    if(wonsz[wonsz.size()-1].y >= 3+rozmiar) czy_koniec = true;
    if(licz_ilosc_danego_segmentu_w_wezu(wonsz[wonsz.size()-1]) > 1) czy_koniec = true;
    if(czy_koniec){
        cout << "\a";
        gotoxy(5,7);
        cout << "GAME OVER !!!";
        efekt_zakonczenia();
    return czy_koniec;
    }
}

void rysuj_glowe_weza(){
    SetConsoleTextAttribute(hConsole, pozycja_RGB);
    for(segment s : wonsz){
        gotoxy(s.x,s.y);
        cout << SQ;
    }
    SetConsoleTextAttribute(hConsole, 7);
}

void usun_ogon_weza(){
    gotoxy(wonsz[0].x, wonsz[0].y);
    cout<<" ";
    gotoxy(wonsz[0].x, wonsz[0].y);
    cout<<" ";
    wonsz.erase(wonsz.begin());
}


int main_game(){
    int score = 0;

    srand(time(NULL));

    ShowConsoleCursor(false);

    wonsz.push_back({45,4});
    wonsz.push_back({45,5});
    wonsz.push_back({45,6});
    wonsz.push_back({45,7});
    wonsz.push_back({45,8});
    //kolejnosc w wonszu:
    //na poczatku ogon, na koncu glowa


    string kierunek = "DOL";

    pokaz_startup_screen();
    obsluga_menu_glownego();


    if(start){
        czysc_ekran();
        pokaz_plansze();
    }

    int delay = 200/difficulty;

    generuj_owoce();
    generuj_owoce(2);

    while(start){
        ShowConsoleCursor(false);
        if(kbhit()){
            int klawisz = getch();
            if(klawisz == 224){
                int strzalka = getch();
                if(strzalka == 72 && kierunek!="DOL") kierunek ="GORA";
                if(strzalka == 80 && kierunek!="GORA") kierunek ="DOL";
                if(strzalka == 75 && kierunek!="PRAWO") kierunek ="LEWO";
                if(strzalka == 77 && kierunek!="LEWO") kierunek ="PRAWO";
            }
        }

        if(kierunek=="PRAWO") wonsz.push_back( {  wonsz[wonsz.size()-1].x + 1,wonsz[wonsz.size()-1].y } );
        if(kierunek=="DOL") wonsz.push_back( {  wonsz[wonsz.size()-1].x,wonsz[wonsz.size()-1].y + 1 } );
        if(kierunek=="LEWO") wonsz.push_back( {  wonsz[wonsz.size()-1].x - 1,wonsz[wonsz.size()-1].y } );
        if(kierunek=="GORA") wonsz.push_back( {  wonsz[wonsz.size()-1].x,wonsz[wonsz.size()-1].y - 1 } );

        rysuj_glowe_weza();

        if(warunki_zakonczenia()) return 0;

        if(wonsz[wonsz.size()-1].x == owoc.x && wonsz[wonsz.size()-1].y == owoc.y){
            generuj_owoce(1);
            score++;
        }
        else if(wonsz[wonsz.size()-1].x == bomba.x && wonsz[wonsz.size()-1].y == bomba.y){
            usun_ogon_weza();
            usun_ogon_weza();
            generuj_owoce(2);
            score--;
        }
        else usun_ogon_weza();

        gotoxy(2,5);
        cout << "score:  " << score << endl;
        Sleep(delay);
    }
}

int main(){
    while(true){
        main_game();
        system("cls");
        if(kbhit()){
            int klawisz = getch();
            if(klawisz == 27){
                return 0;
            }
        }
    }
}

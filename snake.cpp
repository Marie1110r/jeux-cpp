#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>

using namespace std;

// Dimensions du terrain
const int LARGEUR = 40;
const int HAUTEUR = 20;

// Directions
enum Direction { STOP = 0, GAUCHE, DROITE, HAUT, BAS };

// Fonction pour positionner le curseur
void deplacerCurseur(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Fonction pour cacher le curseur
void cacherCurseur() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

class JeuSerpent {
private:
    bool gameOver;
    int score;
    
    // Position de la tête du serpent
    int tetex, tetey;
    
    // Position du fruit
    int fruitx, fruity;
    
    // Queue du serpent
    vector<pair<int, int>> queue;
    
    Direction dir;
    
    // Pour stocker l'ancien état du terrain
    char terrain[HAUTEUR][LARGEUR];

public:
    JeuSerpent() {
        gameOver = false;
        score = 0;
        dir = STOP;
        
        // Position initiale du serpent (centre)
        tetex = LARGEUR / 2;
        tetey = HAUTEUR / 2;
        
        // Position aléatoire du fruit
        srand(time(0));
        fruitx = rand() % LARGEUR;
        fruity = rand() % HAUTEUR;
        
        // Initialiser le terrain
        for (int i = 0; i < HAUTEUR; i++) {
            for (int j = 0; j < LARGEUR; j++) {
                terrain[i][j] = ' ';
            }
        }
    }
    
    void AfficherInitial() {
        system("cls");
        cacherCurseur();
        
        // Bordure supérieure
        for (int i = 0; i < LARGEUR + 2; i++)
            cout << "#";
        cout << endl;
        
        // Terrain de jeu
        for (int i = 0; i < HAUTEUR; i++) {
            cout << "#";
            for (int j = 0; j < LARGEUR; j++) {
                cout << " ";
            }
            cout << "#" << endl;
        }
        
        // Bordure inférieure
        for (int i = 0; i < LARGEUR + 2; i++)
            cout << "#";
        cout << endl;
        
        cout << "Score: 0" << endl;
        cout << "Utilisez Z, Q, S, D pour diriger le serpent" << endl;
        cout << "Appuyez sur X pour quitter" << endl;
    }
    
    void Afficher() {
        // Créer le nouveau terrain
        char nouveauTerrain[HAUTEUR][LARGEUR];
        
        // Initialiser avec des espaces
        for (int i = 0; i < HAUTEUR; i++) {
            for (int j = 0; j < LARGEUR; j++) {
                nouveauTerrain[i][j] = ' ';
            }
        }
        
        // Placer le fruit
        nouveauTerrain[fruity][fruitx] = 'F';
        
        // Placer la queue
        for (int k = 0; k < queue.size(); k++) {
            if (queue[k].first >= 0 && queue[k].first < LARGEUR &&
                queue[k].second >= 0 && queue[k].second < HAUTEUR) {
                nouveauTerrain[queue[k].second][queue[k].first] = 'o';
            }
        }
        
        // Placer la tête
        if (tetex >= 0 && tetex < LARGEUR && tetey >= 0 && tetey < HAUTEUR) {
            nouveauTerrain[tetey][tetex] = 'O';
        }
        
        // Afficher uniquement les changements
        for (int i = 0; i < HAUTEUR; i++) {
            for (int j = 0; j < LARGEUR; j++) {
                if (terrain[i][j] != nouveauTerrain[i][j]) {
                    deplacerCurseur(j + 1, i + 1);
                    cout << nouveauTerrain[i][j];
                    terrain[i][j] = nouveauTerrain[i][j];
                }
            }
        }
        
        // Mettre à jour le score
        deplacerCurseur(7, HAUTEUR + 2);
        cout << score << "   ";
        
        // Remettre le curseur en position invisible
        deplacerCurseur(0, HAUTEUR + 5);
    }
    
    void Controles() {
        if (_kbhit()) {
            switch (_getch()) {
                case 'z':
                case 'Z':
                    if (dir != BAS) dir = HAUT;
                    break;
                case 's':
                case 'S':
                    if (dir != HAUT) dir = BAS;
                    break;
                case 'q':
                case 'Q':
                    if (dir != DROITE) dir = GAUCHE;
                    break;
                case 'd':
                case 'D':
                    if (dir != GAUCHE) dir = DROITE;
                    break;
                case 'x':
                case 'X':
                    gameOver = true;
                    break;
            }
        }
    }
    
    void Logique() {
        if (dir == STOP) return;
        
        // Sauvegarder la position actuelle de la tête
        int prevx = tetex;
        int prevy = tetey;
        
        // Déplacer la tête selon la direction
        switch (dir) {
            case GAUCHE:
                tetex--;
                break;
            case DROITE:
                tetex++;
                break;
            case HAUT:
                tetey--;
                break;
            case BAS:
                tetey++;
                break;
            default:
                break;
        }
        
        // Collision avec les murs
        if (tetex < 0 || tetex >= LARGEUR || tetey < 0 || tetey >= HAUTEUR) {
            gameOver = true;
            return;
        }
        
        // Collision avec la queue
        for (int i = 0; i < queue.size(); i++) {
            if (queue[i].first == tetex && queue[i].second == tetey) {
                gameOver = true;
                return;
            }
        }
        
        // Ajouter la position précédente à la queue
        if (queue.size() > 0) {
            queue.insert(queue.begin(), make_pair(prevx, prevy));
            queue.pop_back();
        }
        
        // Manger le fruit
        if (tetex == fruitx && tetey == fruity) {
            score += 10;
            
            // Nouvelle position pour le fruit
            fruitx = rand() % LARGEUR;
            fruity = rand() % HAUTEUR;
            
            // Agrandir la queue
            queue.push_back(make_pair(prevx, prevy));
        }
    }
    
    bool EstTermine() {
        return gameOver;
    }
    
    int ObtenirScore() {
        return score;
    }
};

int main() {
    JeuSerpent jeu;
    
    cout << "=== JEU DU SERPENT ===" << endl;
    cout << "Appuyez sur une touche pour commencer..." << endl;
    _getch();
    
    jeu.AfficherInitial();
    
    while (!jeu.EstTermine()) {
        jeu.Afficher();
        jeu.Controles();
        jeu.Logique();
        Sleep(100); // Vitesse du jeu (en millisecondes)
    }
    
    system("cls");
    cout << "========================================" << endl;
    cout << "          GAME OVER!" << endl;
    cout << "========================================" << endl;
    cout << "Score final: " << jeu.ObtenirScore() << endl;
    cout << "========================================" << endl;
    
    return 0;
}

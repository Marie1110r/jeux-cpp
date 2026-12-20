#include <iostream>
#include <vector>
using namespace std;

class TicTacToe {
private:
    vector<vector<char>> grille;
    char joueurActuel;
    
public:
    // Constructeur
    TicTacToe() {
        grille = vector<vector<char>>(3, vector<char>(3, ' '));
        joueurActuel = 'X';
    }
    
    // Afficher la grille
    void afficherGrille() {
        cout << "\n";
        for (int i = 0; i < 3; i++) {
            cout << " " << grille[i][0] << " | " << grille[i][1] << " | " << grille[i][2] << "\n";
            if (i < 2) cout << "---|---|---\n";
        }
        cout << "\n";
    }
    
    // Afficher les numéros de cases
    void afficherNumeros() {
        cout << "\nNuméros des cases :\n";
        cout << " 1 | 2 | 3\n";
        cout << "---|---|---\n";
        cout << " 4 | 5 | 6\n";
        cout << "---|---|---\n";
        cout << " 7 | 8 | 9\n\n";
    }
    
    // Vérifier si une case est vide
    bool caseVide(int ligne, int colonne) {
        return grille[ligne][colonne] == ' ';
    }
    
    // Placer un symbole
    bool placerSymbole(int position) {
        if (position < 1 || position > 9) {
            return false;
        }
        
        int ligne = (position - 1) / 3;
        int colonne = (position - 1) % 3;
        
        if (caseVide(ligne, colonne)) {
            grille[ligne][colonne] = joueurActuel;
            return true;
        }
        return false;
    }
    
    // Vérifier victoire
    bool verifierVictoire() {
        // Vérifier lignes
        for (int i = 0; i < 3; i++) {
            if (grille[i][0] == joueurActuel && 
                grille[i][1] == joueurActuel && 
                grille[i][2] == joueurActuel) {
                return true;
            }
        }
        
        // Vérifier colonnes
        for (int i = 0; i < 3; i++) {
            if (grille[0][i] == joueurActuel && 
                grille[1][i] == joueurActuel && 
                grille[2][i] == joueurActuel) {
                return true;
            }
        }
        
        // Vérifier diagonales
        if (grille[0][0] == joueurActuel && 
            grille[1][1] == joueurActuel && 
            grille[2][2] == joueurActuel) {
            return true;
        }
        
        if (grille[0][2] == joueurActuel && 
            grille[1][1] == joueurActuel && 
            grille[2][0] == joueurActuel) {
            return true;
        }
        
        return false;
    }
    
    // Vérifier match nul
    bool verifierMatchNul() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grille[i][j] == ' ') {
                    return false;
                }
            }
        }
        return true;
    }
    
    // Changer de joueur
    void changerJoueur() {
        joueurActuel = (joueurActuel == 'X') ? 'O' : 'X';
    }
    
    // Obtenir le joueur actuel
    char getJoueurActuel() {
        return joueurActuel;
    }
    
    // Jouer une partie
    void jouer() {
        int position;
        bool jeuEnCours = true;
        
        cout << "Morpion\n";
        afficherNumeros();
        
        while (jeuEnCours) {
            afficherGrille();
            cout << "Joueur " << joueurActuel << ", entrez le numéro de case (1-9) : ";
            cin >> position;
            
            // Vérifier entrée invalide
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Entrée invalide ! Utilisez un nombre entre 1 et 9.\n";
                continue;
            }
            
            // Tenter de placer le symbole
            if (placerSymbole(position)) {
                // Vérifier victoire
                if (verifierVictoire()) {
                    afficherGrille();
                    cout << "🎉 Le joueur " << joueurActuel << " a gagné ! 🎉\n";
                    jeuEnCours = false;
                }
                // Vérifier match nul
                else if (verifierMatchNul()) {
                    afficherGrille();
                    cout << "Match nul ! Aucun gagnant.\n";
                    jeuEnCours = false;
                }
                // Continuer le jeu
                else {
                    changerJoueur();
                }
            } else {
                cout << "Case invalide ou déjà occupée ! Réessayez.\n";
            }
        }
    }
};

// Fonction principale
int main() {
    char rejouer;
    
    do {
        TicTacToe jeu;
        jeu.jouer();
        
        cout << "\nVoulez-vous rejouer ? (o/n) : ";
        cin >> rejouer;
        
    } while (rejouer == 'o' || rejouer == 'O');
    
    cout << "Merci d'avoir joué !\n";
    return 0;
}

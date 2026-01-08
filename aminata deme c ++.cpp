#include <iostream>
#include <string>
#include <iomanip>
#include <limits> // Pour std::numeric_limits
using namespace std;

// ==================== STRUCTURES DE DONNEES ====================
struct Facture {
    int idFact;
    float montant;
    string objet;
    string idCl;
};

struct Client {
    string idCl;
    string nom;
    string filiere;
    string niveau;
};

// ==================== VARIABLES GLOBALES ====================
const int N = 3, M = 4; // Dimensions de la matrice
const int P = 8; // Nombre de clients
const int TOTAL_FACTURES = 12; // Total des factures

Facture factures[TOTAL_FACTURES];
Client clients[P];

// ==================== SOUS-PROGRAMMES ====================

// 1. Remplir la matrice des factures
void remplir_fact() {
    // Données fournies
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    float montants[] = {150000, 200000, 250000, 600000, 150000, 250000, 
                       100000, 800000, 700000, 200000, 400000, 300000};
    string objets[] = {"inscription", "mensualite", "inscription", "mensualite",
                      "tenue", "inscription", "tenue", "mensualite",
                      "mensualite", "tenue", "inscription", "inscription"};
    string idCls[] = {"cl002", "cl002", "cl001", "cl001", "cl002", "cl003",
                     "cl003", "cl003", "cl002", "cl004", "cl005", "cl006"};
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        factures[i].idFact = ids[i];
        factures[i].montant = montants[i];
        factures[i].objet = objets[i];
        factures[i].idCl = idCls[i];
    }
}

// 2. Remplir le tableau des clients
void remplir_client() {
    string ids[] = {"cl001", "cl002", "cl003", "cl004", "cl005", "cl006", "cl007", "cl008"};
    string noms[] = {"Moussa Sarr", "Jean Diouf", "Djibril Fall", "Omar Seck", 
                     "Awa Ly", "Marieme Fall", "Oumy Dieng", "Maty Mbaye"};
    string filieres[] = {"ir", "ir", "mai", "ir", "mai", "mai", "ir", "ir"};
    string niveaux[] = {"master2", "master2", "master1", "master2", "master2", 
                       "master1", "master2", "master2"};
    
    for(int i = 0; i < P; i++) {
        clients[i].idCl = ids[i];
        clients[i].nom = noms[i];
        clients[i].filiere = filieres[i];
        clients[i].niveau = niveaux[i];
    }
}

// 3. Nombre de clients
int nb_client() {
    return P;
}

// 4. Total des inscriptions
float total_inscription() {
    float total = 0;
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        if(factures[i].objet == "inscription") {
            total += factures[i].montant;
        }
    }
    return total;
}

// 5. Total des inscriptions par filière
void total_inscription_par_filiere() {
    float total_ir = 0, total_mai = 0;
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        if(factures[i].objet == "inscription") {
            // Trouver le client correspondant
            for(int j = 0; j < P; j++) {
                if(clients[j].idCl == factures[i].idCl) {
                    if(clients[j].filiere == "ir") {
                        total_ir += factures[i].montant;
                    } else if(clients[j].filiere == "mai") {
                        total_mai += factures[i].montant;
                    }
                    break;
                }
            }
        }
    }
    
    cout << "\n=== TOTAL INSCRIPTIONS PAR FILIERE ===" << endl;
    cout << fixed << setprecision(0);
    cout << "IR: " << total_ir << " FCFA" << endl;
    cout << "MAI: " << total_mai << " FCFA" << endl;
    cout << setprecision(2); // Réinitialiser
}

// 6. Moyenne des mensualités
float moyenne_mensualite() {
    float total = 0;
    int count = 0;
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        if(factures[i].objet == "mensualite") {
            total += factures[i].montant;
            count++;
        }
    }
    
    if(count == 0) return 0;
    return total / count;
}

// 7. Total paiement par ID client
float total_paiement_idcl(string idCl) {
    float total = 0;
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        if(factures[i].idCl == idCl) {
            total += factures[i].montant;
        }
    }
    return total;
}

// 8. Total paiement par niveau
void total_paiement_niveau() {
    float total_master1 = 0, total_master2 = 0;
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        // Trouver le niveau du client
        for(int j = 0; j < P; j++) {
            if(clients[j].idCl == factures[i].idCl) {
                if(clients[j].niveau == "master1") {
                    total_master1 += factures[i].montant;
                } else if(clients[j].niveau == "master2") {
                    total_master2 += factures[i].montant;
                }
                break;
            }
        }
    }
    
    cout << "\n=== TOTAL PAIEMENT PAR NIVEAU ===" << endl;
    cout << fixed << setprecision(0);
    cout << "Master1: " << total_master1 << " FCFA" << endl;
    cout << "Master2: " << total_master2 << " FCFA" << endl;
    cout << setprecision(2); // Réinitialiser
}

// 9. Total paiement par nom étudiant
float total_paiement_nom(string nom) {
    string idCl = "";
    
    // Trouver l'ID du client par son nom
    for(int i = 0; i < P; i++) {
        if(clients[i].nom == nom) {
            idCl = clients[i].idCl;
            break;
        }
    }
    
    if(idCl == "") {
        cout << "Client non trouve !" << endl;
        return 0;
    }
    
    return total_paiement_idcl(idCl);
}

// 10. Affichage par ordre montant/objet
void affichage_ordre_montant_objet() {
    // Créer une copie pour trier
    Facture temp[TOTAL_FACTURES];
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        temp[i] = factures[i];
    }
    
    // Tri à bulles par montant décroissant
    for(int i = 0; i < TOTAL_FACTURES-1; i++) {
        for(int j = 0; j < TOTAL_FACTURES-i-1; j++) {
            if(temp[j].montant < temp[j+1].montant) {
                Facture swap = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = swap;
            }
        }
    }
    
    cout << "\n=== AFFICHAGE PAR ORDRE MONTANT ===" << endl;
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(15) << "Objet" 
         << setw(10) << "ID Client" << endl;
    cout << "--------------------------------------------" << endl;
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        cout << left << setw(10) << temp[i].idFact
             << fixed << setprecision(0)
             << setw(15) << temp[i].montant
             << setw(15) << temp[i].objet
             << setw(10) << temp[i].idCl << endl;
    }
    cout << setprecision(2); // Réinitialiser
}

// 11. Montant maximum -> objet de paiement
void maxMontant() {
    float max = 0;
    string objet_max = "";
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        if(factures[i].montant > max) {
            max = factures[i].montant;
            objet_max = factures[i].objet;
        }
    }
    
    cout << "\n=== OBJET AVEC MONTANT MAXIMUM ===" << endl;
    cout << "Objet: " << objet_max << endl;
    cout << fixed << setprecision(0);
    cout << "Montant: " << max << " FCFA" << endl;
    cout << setprecision(2); // Réinitialiser
}

// 12. Liste des versements par ID client
void liste_versement_idcl(string idCl) {
    cout << "\n=== LISTE DES VERSEMENTS POUR " << idCl << " ===" << endl;
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(15) << "Objet" << endl;
    cout << "-----------------------------------" << endl;
    
    bool found = false;
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        if(factures[i].idCl == idCl) {
            cout << left << setw(10) << factures[i].idFact
                 << fixed << setprecision(0)
                 << setw(15) << factures[i].montant
                 << setw(15) << factures[i].objet << endl;
            found = true;
        }
    }
    
    if(!found) {
        cout << "Aucun versement trouve pour ce client." << endl;
    }
    cout << setprecision(2); // Réinitialiser
}

// 13. Trier tableau client par nom
void trier_client_nom() {
    // Copie du tableau
    Client temp[P];
    for(int i = 0; i < P; i++) {
        temp[i] = clients[i];
    }
    
    // Tri à bulles par ordre alphabétique
    for(int i = 0; i < P-1; i++) {
        for(int j = 0; j < P-i-1; j++) {
            if(temp[j].nom > temp[j+1].nom) {
                Client swap = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = swap;
            }
        }
    }
    
    cout << "\n=== CLIENTS TRIES PAR NOM ===" << endl;
    cout << left << setw(10) << "ID" 
         << setw(20) << "Nom" 
         << setw(10) << "Filiere" 
         << setw(10) << "Niveau" << endl;
    cout << "---------------------------------------------" << endl;
    
    for(int i = 0; i < P; i++) {
        cout << left << setw(10) << temp[i].idCl
             << setw(20) << temp[i].nom
             << setw(10) << temp[i].filiere
             << setw(10) << temp[i].niveau << endl;
    }
}

// 14. Trier facture par montant
void trier_facture_montant() {
    // Copie du tableau
    Facture temp[TOTAL_FACTURES];
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        temp[i] = factures[i];
    }
    
    // Tri à bulles par montant croissant
    for(int i = 0; i < TOTAL_FACTURES-1; i++) {
        for(int j = 0; j < TOTAL_FACTURES-i-1; j++) {
            if(temp[j].montant > temp[j+1].montant) {
                Facture swap = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = swap;
            }
        }
    }
    
    cout << "\n=== FACTURES TRIEES PAR MONTANT (CROISSANT) ===" << endl;
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(15) << "Objet" 
         << setw(10) << "ID Client" << endl;
    cout << "--------------------------------------------" << endl;
    
    for(int i = 0; i < TOTAL_FACTURES; i++) {
        cout << left << setw(10) << temp[i].idFact
             << fixed << setprecision(0)
             << setw(15) << temp[i].montant
             << setw(15) << temp[i].objet
             << setw(10) << temp[i].idCl << endl;
    }
    cout << setprecision(2); // Réinitialiser
}

// Fonction pour mettre en pause l'affichage
void pause() {
    cout << "\nAppuyez sur Entree pour continuer...";
    cin.ignore();
    cin.get();
}

// ==================== FONCTION PRINCIPALE ====================
int main() {
    // Initialisation des données
    remplir_fact();
    remplir_client();
    
    int choix;
    string idCl, nom;
    
    do {
        cout << "\n========== MENU PRINCIPAL ==========" << endl;
        cout << "1.  Nombre de clients" << endl;
        cout << "2.  Total des inscriptions" << endl;
        cout << "3.  Total inscriptions par filiere" << endl;
        cout << "4.  Moyenne des mensualites" << endl;
        cout << "5.  Total paiement par ID client" << endl;
        cout << "6.  Total paiement par niveau" << endl;
        cout << "7.  Total paiement par nom etudiant" << endl;
        cout << "8.  Affichage par ordre montant/objet" << endl;
        cout << "9.  Montant maximum -> objet" << endl;
        cout << "10. Liste versement par ID client" << endl;
        cout << "11. Trier clients par nom" << endl;
        cout << "12. Trier factures par montant" << endl;
        cout << "0.  Quitter" << endl;
        cout << "Votre choix : ";
        
        // Validation de l'entrée
        if(!(cin >> choix)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Veuillez entrer un nombre valide!" << endl;
            pause();
            continue;
        }
        
        switch(choix) {
            case 1:
                cout << "\nNombre de clients: " << nb_client() << endl;
                pause();
                break;
                
            case 2:
                cout << fixed << setprecision(0);
                cout << "\nTotal des inscriptions: " << total_inscription() << " FCFA" << endl;
                cout << setprecision(2);
                pause();
                break;
                
            case 3:
                total_inscription_par_filiere();
                pause();
                break;
                
            case 4:
                cout << fixed << setprecision(0);
                cout << "\nMoyenne des mensualites: " << moyenne_mensualite() << " FCFA" << endl;
                cout << setprecision(2);
                pause();
                break;
                
            case 5:
                cout << "Entrez l'ID client (ex: cl001): ";
                cin >> idCl;
                cout << fixed << setprecision(0);
                cout << "Total paiement pour " << idCl << ": " 
                     << total_paiement_idcl(idCl) << " FCFA" << endl;
                cout << setprecision(2);
                pause();
                break;
                
            case 6:
                total_paiement_niveau();
                pause();
                break;
                
            case 7:
                cin.ignore(); // Vider le buffer
                cout << "Entrez le nom complet de l'etudiant: ";
                getline(cin, nom);
                cout << fixed << setprecision(0);
                cout << "Total paiement pour " << nom << ": " 
                     << total_paiement_nom(nom) << " FCFA" << endl;
                cout << setprecision(2);
                pause();
                break;
                
            case 8:
                affichage_ordre_montant_objet();
                pause();
                break;
                
            case 9:
                maxMontant();
                pause();
                break;
                
            case 10:
                cout << "Entrez l'ID client (ex: cl001): ";
                cin >> idCl;
                liste_versement_idcl(idCl);
                pause();
                break;
                
            case 11:
                trier_client_nom();
                pause();
                break;
                
            case 12:
                trier_facture_montant();
                pause();
                break;
                
            case 0:
                cout << "Au revoir !" << endl;
                break;
                
            default:
                cout << "Choix invalide !" << endl;
                pause();
        }
        
    } while(choix != 0);
    
    return 0;
}
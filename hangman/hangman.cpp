// Inclusiune biblioteci standard
#include <iostream>    // Pentru input/output (std::cin, std::cout)
#include <string>      // Pentru clasa std::string
#include <vector>      // Pentru clasa std::vector
#include <cstdlib>     // Pentru funcția rand()
#include <ctime>       // Pentru funcția time()
#include <cctype>      // Pentru isalpha() și tolower()

// Funcție care desenează omul spânzurat în funcție de vieți rămase
void drawHangman(int lives) {
    // Vector cu 7 stadii de desen pentru omul spânzurat (de la gol la complet)
    std::vector<std::string> stages = {
        "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========",     // Stadiu 0: Doar galantă (6 vieți)
        "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========",        // Stadiu 1: Capul (5 vieți)
        "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========",        // Stadiu 2: Corpul (4 vieți)
        "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========",       // Stadiu 3: Brațul stâng (3 vieți)
        "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========",       // Stadiu 4: Brațul drept (2 vieți)
        "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========",       // Stadiu 5: Piciorul stâng (1 viață)
        "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n========="        // Stadiu 6: Piciorul drept (0 vieți - game over)
    };
    // Afișează stadiul corespunzător: 6 - lives dă indexul corect
    std::cout << stages[6 - lives] << std::endl;
}

// Funcția principală a programului
int main() {
    // Vector cu cuvintele pe care jucătorul le va trebui să ghicească
    std::vector<std::string> words{"apple", "house", "music", "river", "plane", "computer", "garden", "friend", "school", "animal"};
    
    // Variabilă pentru a determina dacă jucătorul vrea să joace din nou
    char playAgain = 'y';
    
    // Buclă principală - joacă cât timp jucătorul răspunde cu 'y' sau 'Y'
    while (std::tolower(playAgain) == 'y') {
        // Inițializează generatorul de numere aleatoare cu ora curentă
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        
        // Alege un cuvânt aleatoriu din vector
        std::string secret = words[std::rand() % words.size()];
        
        // Creează un string cu underscore-uri pentru fiecare literă din cuvântul secret
        std::string guess(secret.size(), '_');
        
        // String gol pentru a stoca literele deja încercate
        std::string tried;
        
        // Inițializează vieți disponibile la 6
        int lives = 6;

        // Afișează instruțiunile jocului
        std::cout << "Simple Hangman Game\n";
        std::cout << "Instructions: Guess the letters in the hidden word. You have 6 lives.\n";
        std::cout << "Each wrong guess draws part of the hangman. Win by guessing the word before running out of lives!\n\n";
        
        // Bucla principală a jocului - continuă cât timp jucătorul are vieți ȘI nu a ghicit cuvântul
        while (lives > 0 && guess != secret) {
            // Afișează desenul omului spânzurat
            drawHangman(lives);
            
            // Afișează cuvântul cu literele ghicite și underscore-uri pentru restul
            std::cout << "\nWord: ";
            for (char c : guess) std::cout << c << ' ';  // Parcurge fiecare caracter și îl afișează
            
            // Afișează numărul de vieți rămase
            std::cout << "\nLives: " << lives;
            
            // Dacă sunt litere încercate, afișează-le
            if (!tried.empty()) std::cout << "  Tried: " << tried;
            
            // Cere jucătorului să introducă o literă
            std::cout << "\nEnter a letter: ";

            // Variabilă pentru a stoca litera introdusă
            char letter;
            std::cin >> letter;
            
            // Validare: verifică dacă intrarea este o literă
            if (!std::isalpha(letter)) {
                std::cout << "Please enter a letter.\n";
                continue;  // Trece la următoarea iterație fără a procesa mai departe
            }

            // Convertește litera la minusculă pentru comparație consistentă
            letter = std::tolower(letter);
            
            // Verifică dacă litera a mai fost încercată
            if (tried.find(letter) != std::string::npos) {
                std::cout << "You already tried '" << letter << "'.\n";
                continue;  // Trece la următoarea iterație
            }

            // Adaugă litera la lista de litere încercate
            tried += letter;
            
            // Variabilă pentru a marca dacă litera a fost găsită în cuvânt
            bool found = false;
            
            // Parcurge cuvântul secret și caută litera
            for (size_t i = 0; i < secret.size(); ++i) {
                // Dacă litera se potrivește cu o literă din cuvânt
                if (secret[i] == letter) {
                    guess[i] = letter;  // Dezvăluie litera în stringul guess
                    found = true;       // Marcează că s-a găsit
                }
            }

            // Dacă litera nu a fost găsită în cuvânt
            if (!found) {
                lives--;  // Scade o viață
                std::cout << "Wrong guess!\n";
            } else {
                // Dacă litera a fost găsită
                std::cout << "Good guess!\n";
            }
        }

        // Afișează desenul final
        drawHangman(lives);
        
        // Verifică dacă jucătorul a câștigat (a ghicit cuvântul)
        if (guess == secret) {
            std::cout << "\nYou won! The word was '" << secret << "'.\n";
        } else {
            // Altfel, jucătorul a pierdut (s-au terminat vieți)
            std::cout << "\nGame over. The word was '" << secret << "'.\n";
        }

        // Cere jucătorului dacă vrea să joace din nou
        std::cout << "Play again? (y/n): ";
        std::cin >> playAgain;
    }

    // Returnează 0 pentru a indica execuția cu succes
    return 0;
}

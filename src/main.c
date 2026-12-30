/* 
   ANA BUDIMIROVIĆ RA67/2023
*/

/* 
    Opis zadatka: 
    Napraviti modul koji predstavlja red. Modul izvesti kao statičku biblioteku. 
    Napisati program koji učitava sliku iz datoteke u formi matrice nula i jedinica. 
    Zatim realizovati modul koji pronalazi najdužu liniju u slici i vraća njenu dužinu u pikselima. 
    Uzeti u obzir da je na pretpostavljenom namenskom procesoru maks dubina poziva funkcije 4.
*/

/* 
    Rešenje zadatka:
    Napravljen je modul koji predstavlja red (queue.c). Modul sadrži strukturu reda i potrebne funkcije za upravljanje istim.
    Implementiran je na takav način da programer može da napravi red od elemenata bilo kog tipa. Prema tome, pri inicijalizaciji
    je potrebno proslediti niz elemenata, veličinu pojedinačnog elementa i ukupan broj elemenata. Prosleđivanje već napravljenog
    niza je potrebno kako bi se izbegla dinamička alokacija memorije (zbog namenskog procesora) i kako ne bi u startu zauzimali
    neki maksimalni broj elemenata u nizu (nepotrebno zauzimanje memorije koja se neće korisiti, ukoliko ima manje elemenata od maks).
    U modulu je red implementiran na način da sadrži dodatnu promenljivu koja čuva informaciju o broju elemenata u redu, tako da se 
    mogu iskoristiti sva mesta u redu. Ovde je izabran kriterijum da program radi što brže, a kriterijum da ima što manje memorije nije
    ispunjen jer je dodata jedna promenljiva u strukturu.

    Učitava se slika iz binarne datoteke, koja je napravljena pokretanjem create_picture.c modula. U sliku se upisuju samo 0 ili 1, te je
    korišćen najmanji tip na određenoj arhitekturi to je uint_least8_t. Main.c i create_pictue.c uključuju config.h zaglavlje, 
    u kom su definisana visina, širina i naziv slike, i naspram njih posle određen tip za promenljive koje predstavljaju koordinate slike i 
    dužinu linije. Na ovaj način se štedi memorija ukoliko je neka slika poprilično mala. Ovaj proces je urađen korišćenjem
    pretprocesorskih direktiva.
    
    Za algoritam pronalaženja najduže linije, korišćen je BFS algoritam, zbog kog je i napravljena dodatna matrica visited, za piksele koji
    su već posećeni u algoritmu. Druga opcija je bila prepisivaje vrednosti u matricu ulazne slike, međutim radi očuvanja ulazne slike
    izabrano je pravljenje matrice visited. Pod najdužom linijom u slici se podrazumeva najveća komponenta jedinica u slici, koja 
    je povezana. Funkcija longest_line() vraća vrednost najduže linije u slici. Kako bi bilo sprovedeno pamćenje obiđenih jedinica u slici
    definisana je struktura Pixel, koja u sebi sadrži koordinate date jedinice.

    Maksimalna dubina poziva funkcija je 4: main() -> find_longest_line() -> push_queue()/pop_queue() -> memcpy()
*/

/* 
    MISRA pravila
    
    - 5.7 No identifier name should be reused. Ovo pravilo nije ispoštovano u for petljama gde su promenljive i, j, iz razloga
    što je pravilo samo preporuka, a kod je čistiji sa inicijaliyacijom promenljivih unutar for petlje.

    - 20.9 The input/output library <stdio.h> shall not be used in production code. Pravilo nije ispoštovano, jer je potrebno proveriti 
    rezultate programa tako što se ispisuju na ekran. Mogao je biti upis u fajl međutim to bi bio dodatan utrošak memorije. Takođe
    ključne funkcije - funkcije za red i za pronalazak najduže linije u sebi ne sadrže printf/scanf...

*/

/* 
    Testiranje:
    - greške koje se tiču fajla:
        1. Otvaranje nepostojećeg fajla - Ispisivanje greške: Couldn't open file. Odmah završetak programa.
        2. Napravljen fajl gde je upisana matrica 5x5, zatim promenjen #define da matrica bude 6x6. Pokrenuta main.c datoteka 
        ispisano File %s is too short. i program je završen.

    - testiranje queue modula - napravljena je test skripta za proveru rada queue modula
        1. Modul radi ukoliko se za tip podataka koji se smeštaju u red uzme int, char,...
        2. Ukoliko se popuni kapacitet reda, funkcija push_queue() vraća FALSE i novi element se ne ubacuje
        3. Ukoliko je red prazan funkcija pop_queue() vraća FALSE 
        4. Head i tail se pomeraju kako treba, nema izlaska van granica

    - razne slike/matrice - za sledeće situacije program je pokazao tačne rezultate:
        1. Dijagonala i jedna i druga
        2. Matrica samo nula
        3. Matrica sve jedinice
        4. Matrica gde postoji vise linija iste dužine 
        5. Matrica koja ima liniju u obliku slova U, L
        6. Razne opcije korišćenjem rand funkcije
*/

/* 
    Pokretanje programa:
    - U config.h headeru postaviti veličinu sliku (HEIGHT, WIDTH), kao i ime slike.
    - Pozicionirati se u napredni-C-projekat direktorijum i prvo pokrenuti create_picture.c modul sledećom komandom: 
        gcc src/create_picture.c -I include -o pic
        ./pic
    - Nakon toga pokrenuti main.c sledećom komandom:
        gcc src/main.c src/longest_line.c -L lib -lqueue -I include -o program
        ./program

*/
#include "line.h"
#include <stdio.h>
#include <assert.h>

static uint_least8_t picture[HEIGHT][WIDTH];
static uint_least8_t visited[HEIGHT][WIDTH];

static bool load_picture(void){
    FILE* file;
    printf("Reading from file %s.\n", FILE_NAME);

    file = fopen(FILE_NAME, "rb");
    if (file == NULL)
	{   printf("Couldn't open file.\n");
        return false;
    }

	size_t elements_read = fread(picture, sizeof(uint_least8_t), HEIGHT*WIDTH, file);
    fclose(file);

    if (elements_read != HEIGHT * WIDTH)
    {
        printf("File %s is too short.\n", FILE_NAME);
        return false;
    }

    if (elements_read == 0)
    {
        printf("No bytes were read from %s.\n", FILE_NAME);
        return false;
    }

    return true;
}

int main(void){

    if (!load_picture())
    {
        printf("Exiting program...\n");
        return 0;
    }

    printf("\nLoaded picture: \n");

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%d ", picture[i][j]);
        }
        printf("\n");
    }

    printf("Start picture processing...\n");

    len_t final_length = find_longest_line(picture, visited);

    printf("\nLongest line is %" PRINT_LEN " pixels long.\n", final_length);

    return 0;
}
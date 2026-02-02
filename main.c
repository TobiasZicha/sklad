#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#define MAX_PRODUCTS 20
#define NAME_LEN 50

struct Product {
    char name[NAME_LEN];
    float price;
    int quantity;
};

struct Product products[MAX_PRODUCTS];
int productCount = 0;

int readInt(const char *prompt, int *out) {
    char buf[64];
    char *end;
    long val;

    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;

    errno = 0;
    val = strtol(buf, &end, 10);
    if (errno != 0 || end == buf) return 0;

    *out = (int)val;
    return 1;
}

int readFloat(const char *prompt, float *out) {
    char buf[64];
    char *end;
    float val;

    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;

    errno = 0;
    val = strtof(buf, &end);
    if (errno != 0 || end == buf) return 0;

    *out = val;
    return 1;
}

void readString(const char *prompt, char *out, int maxLen) {
    printf("%s", prompt);
    fgets(out, maxLen, stdin);
    out[strcspn(out, "\n")] = '\0';
}

void listProducts() {
    if (productCount == 0) {
        printf("\nSklad je prazdny.\n");
        return;
    }

    printf("\nINDEX | NAZEV | CENA | KUSY\n");
    printf("---------------------------------\n");
    for (int i = 0; i < productCount; i++) {
        printf("%d | %s | %.2f Kč | %d\n",
               i, products[i].name, products[i].price, products[i].quantity);
    }
}

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("\nSklad je plny!\n");
        return;
    }

    readString("\nNazev produktu: ", products[productCount].name, NAME_LEN);
    readFloat("Cena: ", &products[productCount].price);
    readInt("Pocet kusu: ", &products[productCount].quantity);

    productCount++;
    printf("Produkt pridan.\n");
}

void searchByName() {
    char name[NAME_LEN];
    readString("\nZadej cely nazev produktu: ", name, NAME_LEN);

    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("\nNalezen:\n");
            printf("Index: %d\nNazev: %s\nCena: %.2f Kč\nKusy: %d\n",
                   i, products[i].name, products[i].price, products[i].quantity);
            return;
        }
    }

    printf("Produkt nenalezen.\n");
}

void searchByPrice() {
    float min, max;
    readFloat("\nCena od: ", &min);
    readFloat("Cena do: ", &max);

    int found = 0;
    for (int i = 0; i < productCount; i++) {
        if (products[i].price >= min && products[i].price <= max) {
            printf("%d | %s | %.2f Kč | %d\n",
                   i, products[i].name, products[i].price, products[i].quantity);
            found = 1;
        }
    }

    if (!found) {
        printf("Zadne produkty v tomto rozmezi.\n");
    }
}

void showDetail() {
    int index;
    readInt("\nZadej index produktu: ", &index);

    if (index < 0 || index >= productCount) {
        printf("Neplatny index.\n");
        return;
    }

    printf("\nDETAIL PRODUKTU\n");
    printf("Index: %d\n", index);
    printf("Nazev: %s\n", products[index].name);
    printf("Cena: %.2f Kč\n", products[index].price);
    printf("Kusy: %d\n", products[index].quantity);
}

void deleteProduct() {
    int index;
    readInt("\nZadej index produktu: ", &index);

    if (index < 0 || index >= productCount) {
        printf("Neplatny index.\n");
        return;
    }

    for (int i = index; i < productCount - 1; i++) {
        products[i] = products[i + 1];
    }

    productCount--;
    printf("Produkt odstranen.\n");
}

void editProduct() {
    int index;
    readInt("\nZadej index produktu: ", &index);

    if (index < 0 || index >= productCount) {
        printf("Neplatny index.\n");
        return;
    }

    readString("Novy nazev: ", products[index].name, NAME_LEN);
    readFloat("Nova cena: ", &products[index].price);
    readInt("Novy pocet kusu: ", &products[index].quantity);

    printf("Produkt upraven.\n");
}

int main() {
    char choice;
    char buf[8];

    do {
        printf("\n==============================\n");
        printf(" SKLADOVE HOSPODARSTVI\n");
        printf("==============================\n");
        printf("1 - Vypis produktu\n");
        printf("2 - Pridat produkt\n");
        printf("3 - Vyhledat podle nazvu\n");
        printf("4 - Vyhledat podle ceny\n");
        printf("5 - Detail produktu\n");
        printf("6 - Smazat produkt\n");
        printf("7 - Upravit produkt\n");
        printf("X - Konec\n");
        printf("Volba: ");

        fgets(buf, sizeof(buf), stdin);
        choice = buf[0];

        switch (choice) {
            case '1': listProducts(); break;
            case '2': addProduct(); break;
            case '3': searchByName(); break;
            case '4': searchByPrice(); break;
            case '5': showDetail(); break;
            case '6': deleteProduct(); break;
            case '7': editProduct(); break;
            case 'X':
            case 'x': printf("Ukoncuji program.\n"); break;
            default: printf("Neplatna volba.\n");
        }

    } while (choice != 'X' && choice != 'x');
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

// main account structure with major money spending categories
struct account {
    double savings;
    double entertainment;
    double events;
    double food;
    double electronics;
    double fashion;
    double home;
    double gifts;
    double pleasure;
    double health;
};

// showing current account 
void showAcc(struct account st) {
    printf("\nKonto:");
    printf("\n\n0. Oszczędności: %.2f", st.savings);
    printf("\n1. Rozrywka: %.2f", st.entertainment);
    printf("\n2. Wyjścia i wydarzenia: %.2f", st.events);
    printf("\n3. Żywność: %.2f", st.food);
    printf("\n4. Elektronika: %.2f", st.electronics);
    printf("\n5. Moda: %.2f", st.fashion);
    printf("\n6. Dom: %.2f", st.home);
    printf("\n7. Prezent: %.2f", st.gifts);
    printf("\n8. Przyjemność: %.2f", st.pleasure);
    printf("\n9. Zdrowie: %.2f", st.health);
}

// creatng new clear account
struct account newAcc(void) {
    struct account myAccount;
    myAccount.savings = 0;
    myAccount.entertainment = 0;
    myAccount.events = 0;
    myAccount.food = 0;
    myAccount.electronics = 0;
    myAccount.fashion = 0;
    myAccount.home = 0;
    myAccount.gifts = 0;
    myAccount.pleasure = 0;
    myAccount.health = 0;
    return myAccount;
}

// creating new account with initial balance
struct account customAcc(double balance) {
    struct account myAccount;
    double half;
    half = balance / 2;
    double fragment;
    fragment = half / 9;
    myAccount.savings = half;
    myAccount.entertainment = fragment;
    myAccount.events = fragment;
    myAccount.food = fragment;
    myAccount.electronics = fragment;
    myAccount.fashion = fragment;
    myAccount.home = fragment;
    myAccount.gifts = fragment;
    myAccount.pleasure = fragment;
    myAccount.health = fragment;
    return myAccount;
}

// adding income to account and splitting it properly
struct account addIncome(struct account st, double income) {
    double half;
    half = income / 2;
    double fragment;
    fragment = half / 9;
    st.savings = st.savings + half;
    st.entertainment = st.entertainment + fragment;
    st.events = st.events + fragment;
    st.food = st.food + fragment;
    st.electronics = st.electronics + fragment;
    st.fashion = st.fashion + fragment;
    st.home = st.home + fragment;
    st.gifts = st.gifts + fragment;
    st.pleasure = st.pleasure + fragment;
    st.health = st.health + fragment;
    printf("\nPrzychód: %.2f Połowa: %.2f Fragment: %.2f", income, half, fragment);
    return st;
}

// adding outcome to selected category (could do switch probably)
struct account addOutcome(struct account st, int category, double outcome) {
    if (category == 0) {
        st.savings = st.savings - outcome;
    } else if (category == 1) {
        st.entertainment = st.entertainment - outcome;
    } else if (category == 2) {
        st.events = st.events - outcome;
    } else if (category == 3) {
        st.food = st.food - outcome;
    } else if (category == 4) {
        st.electronics = st.electronics - outcome;
    } else if (category == 5) {
        st.fashion = st.fashion - outcome;
    } else if (category == 6) {
        st.home = st.home - outcome;
    } else if (category == 7) {
        st.gifts = st.gifts - outcome;
    } else if (category == 8) {
        st.pleasure = st.pleasure - outcome;
    } else if (category == 9) {
        st.health = st.health - outcome;
    } else {
        printf("\nBłędna kategoria");
    }
    return st;
}

// file opening for read function
FILE *openFile(void) {
    FILE *fp;
    fp = fopen("index.dat", "r+b");
    if (fp == NULL) {
        printf("\nPlik nie zostal otwarty");
        exit(1);
    }
    return fp;
}

// file opening for edit function
FILE *editFile(void) {
    FILE *fp;
    fp = fopen("index.dat", "w+b");
    if (fp == NULL) {
        printf("\nPlik nie zostal otwarty");
        exit(1);
    }
    return fp;
}

// loading account structure from file
struct account load(void) {
    FILE *fp;
    fp = openFile();
    struct account buffs;
    fseek(fp, 0, SEEK_SET);
    fread(&buffs, sizeof(struct account), 1, fp);
    fseek(fp, 0, SEEK_SET);
    fclose(fp);
    return buffs;
}

/*
void load (struct account current){
    FILE *fp;
    fp = openFile();
    struct account buffs;
    fseek(fp, 0, SEEK_SET);
    fread(&buffs, sizeof(struct account), 1, fp);
    current = buffs;
    fseek(fp, 0, SEEK_SET);
    fclose(fp);
}
 //nie da się edytować struktury przez wejście do funkcji
 */

 // saving account structure to file
void save(struct account current) {
    FILE *fp;
    fp = editFile();
    fseek(fp, 0, SEEK_SET);
    fwrite(&current, sizeof(struct account), 1, fp);
    fseek(fp, 0, SEEK_SET);
    fclose(fp);
}

// financial app menu logic
struct account menu(struct account current) {
    printf("\n1. wprowadź przychód 2. dodaj wydatek 3. wyzeruj konto 4. wprowadź konto 5. Wyjdź\n Wybierz opcję: ");
    char ch;
    double income, outcome, balance;
    int cat, format;
    do {
        ch = getch();
    } while (ch != '1' && ch != '2' && ch != '3' && ch != '4' && ch != '5');
    if (ch == '1') {
        do {
            printf("\nPodaj wysokość przychodu: ");
            format = scanf("%lf", &income);
            if (format == 0) printf("Błąd formatu");
            fflush(stdin);
        } while (format == 0);
        current = addIncome(current, income);
        return current;
    }
    if (ch == '2') {
        do {
            do {
                printf("\nPodaj numer kategorii: ");
                format = scanf("%d", &cat);
                if (format == 0) printf("Błąd formatu");
                fflush(stdin);
            } while (format == 0);
            if (cat < 0 || cat > 9) {
                printf("\nBłędna kategoria, podaj poprawną: ");
            }
        } while (cat <= 0 || cat >= 9);
        do {
            printf("\nPodaj wysokość wydatku: ");
            format = scanf("%lf", &outcome);
            if (format == 0) printf("Błąd formatu");
            fflush(stdin);
        } while (format == 0);
        current = addOutcome(current, cat, outcome);
        return current;
    }
    if (ch == '3') {
        current = newAcc();
        return current;
    }
    if (ch == '4') {
        do {
            printf("\nPodaj środki: ");
            format = scanf("%lf", &balance);
            if (format == 0) printf("Błąd formatu");
            fflush(stdin);
        } while (format == 0);
        current = customAcc(balance);
        return current;
    }
    if (ch == '5') {
        save(current);
        exit(0);
    }
}

int main() {
    struct account test1;
    test1 = load();
    showAcc(test1);
    while (1) {
        test1 = menu(test1);
        showAcc(test1);
    }
}

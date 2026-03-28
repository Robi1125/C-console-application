#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct data {
    int Hodnota_ID;
    int Hodnota_zn;
    int Hodnota_1;
    double Hodnota_2; 
} DATA;

typedef struct parse {
    char Poznamka_ID[50];
    double Poznamka_N1;
    int Poznamka_Hodina;
    int Poznamka_Minuta;
    char Poznamka_T[50];
} PARSE;

typedef struct string {
    char id[50];
    DATA data;            
    PARSE parse;  
    struct string *dalsi2;
} STRING;

void vymen(STRING **prvy) {
    int c1, c2;
    scanf("%d %d", &c1, &c2);
    STRING *sucasny1 = *prvy, *sucasny2 = *prvy;
    STRING *prev1 = NULL, *prev2 = NULL;
    int index = 1, index1 = 1;

    while (sucasny1 && index < c1) {
        prev1 = sucasny1;
        sucasny1 = sucasny1->dalsi2;
        index++;
    }
    while (sucasny2 && index1 < c2) {
        prev2 = sucasny2;
        sucasny2 = sucasny2->dalsi2;
        index1++;
    }

    if (prev1) {
        prev1->dalsi2 = sucasny2;
    } else {
        *prvy = sucasny2;
    }

    if (prev2) {
        prev2->dalsi2 = sucasny1;
    } else {
        *prvy = sucasny1;
    }
    STRING *temp = sucasny1->dalsi2;
    sucasny1->dalsi2 = sucasny2->dalsi2;
    sucasny2->dalsi2 = temp;
}
void a(STRING **prvy) {
    double cast2, c4;
    int Y, cast3, hodina, minuta, c1, c2, c3;
    char line[400], cast1[50], cast4[50], id[50];
    scanf("%d", &Y);
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    scanf("%d %d %d %lf", &c1, &c2, &c3, &c4);
    getchar();
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = '\0';
    STRING *novy = (STRING *)malloc(sizeof(STRING));
    if (strcmp(line, "####")==0) {
        novy->data.Hodnota_1 = c3;
        novy->data.Hodnota_2 = c4;
        novy->data.Hodnota_ID = c1;
        novy->data.Hodnota_zn = c2;
        novy->parse.Poznamka_Hodina = -1;
        novy->parse.Poznamka_Minuta = -1;
        novy->parse.Poznamka_N1 = -1;
        strncpy(novy->id, id, sizeof(novy->id));
        strncpy(novy->parse.Poznamka_T, "NaN", sizeof(novy->parse.Poznamka_T));
        strncpy(novy->parse.Poznamka_ID, "NaN", sizeof(novy->parse.Poznamka_ID));
    } else {
        sscanf(line, "%[^#]#%lf#%d#%[^#]", cast1, &cast2, &cast3, cast4);
        hodina = cast3 / 100;
        minuta = cast3 % 100;
        novy->data.Hodnota_1 = c3;
        novy->data.Hodnota_2 = c4;
        novy->data.Hodnota_ID = c1;
        novy->data.Hodnota_zn = c2;
        novy->parse.Poznamka_Hodina = hodina;
        novy->parse.Poznamka_Minuta = minuta;
        novy->parse.Poznamka_N1 = cast2;
        strncpy(novy->id, id, sizeof(novy->id));
        strncpy(novy->parse.Poznamka_T, cast4, sizeof(novy->parse.Poznamka_T));
        strncpy(novy->parse.Poznamka_ID, cast1, sizeof(novy->parse.Poznamka_ID));
    }
    novy->dalsi2 = NULL;

    STRING *sucasny = *prvy;
    STRING *previous = NULL;
    int pozicia = 0;

    while (sucasny != NULL && pozicia < Y - 1) {
        previous = sucasny;
        sucasny = sucasny->dalsi2;
        pozicia++;
    }

    if (sucasny == NULL) {
        if (previous == NULL) {
            *prvy = novy; 
        } else {
            previous->dalsi2 = novy;
        }
    } else {
        if (previous == NULL) {
            novy->dalsi2 = *prvy;
            *prvy = novy;
        } else {
            novy->dalsi2 = sucasny;
            previous->dalsi2 = novy;
        }
    }
}
void s(STRING **prvy) {
    if (*prvy == NULL) {
        printf("S: Spajany zoznam nie je vytvoreny.\n");
        return;
    }

    char id[50];
    scanf("%s", id);

    STRING *sucasny = *prvy;
    STRING *previous = NULL;
    int counter = 0;

    while (sucasny != NULL) {
        if (strcmp(sucasny->id, id) == 0) { 
            if (previous == NULL) {
                *prvy = sucasny->dalsi2;
            } else {
                previous->dalsi2 = sucasny->dalsi2;
            }
            STRING *vymazanie = sucasny;
            sucasny = sucasny->dalsi2;
            free(vymazanie);
            counter++;
        } else {
            previous = sucasny;
            sucasny = sucasny->dalsi2;
        }
    }

    if (counter > 0) {
        printf("S: Vymazalo sa : %d zaznamov !\n", counter);
    } 
}

void m(STRING **prvy, FILE *fr, FILE *frr, FILE *frrr) {
     if (fr == NULL || frr == NULL || frrr == NULL) {
        printf("M: Neotvoreny subor.\n");
        return;
    }

	rewind(fr);
	rewind(frr);
	rewind(frrr);
    if (*prvy) {
        STRING *sucasny = *prvy;
        while (sucasny) {
            STRING *next = sucasny->dalsi2;
            free(sucasny);
            sucasny = next;
        }
        *prvy = NULL;
    }

    STRING *head = NULL, *tail = NULL;
    int a, b, c, i = 0;
    double d;
    char id[50], line[400], cast1[50], cast4[50];
    double cast2;
    int cast3, hodina, minuta;

    while ((fscanf(fr, "%d %d %d %lf", &a, &b, &c, &d) == 4) &&
           (fscanf(frr, "%s", id) == 1) &&
           (fgets(line, sizeof(line), frrr) != NULL)) {
        line[strcspn(line, "\n")] = '\0';
        STRING *list = malloc(sizeof(STRING));
        if (strcmp(line, "####") == 0) {
            strncpy(list->id, id, sizeof(list->id) - 1);
            list->id[sizeof(list->id) - 1] = '\0';
            list->data.Hodnota_ID = a;
            list->data.Hodnota_zn = b;
            list->data.Hodnota_1 = c;
            list->data.Hodnota_2 = d;
            list->parse.Poznamka_N1 = -1;
            list->parse.Poznamka_Hodina = -1;
            list->parse.Poznamka_Minuta = -1;
            strncpy(list->parse.Poznamka_ID, "NaN", sizeof(list->parse.Poznamka_ID) - 1);
            strncpy(list->parse.Poznamka_T, "NaN", sizeof(list->parse.Poznamka_T) - 1);
        } else {
            sscanf(line, "%[^#]#%lf#%d#%[^#]", cast1, &cast2, &cast3, cast4);
            hodina = cast3 / 100;
            minuta = cast3 % 100;
            strncpy(list->id, id, sizeof(list->id) - 1);
            list->data.Hodnota_ID = a;
            list->data.Hodnota_zn = b;
            list->data.Hodnota_1 = c;
            list->data.Hodnota_2 = d;
            list->parse.Poznamka_N1 = cast2;
            list->parse.Poznamka_Hodina = hodina;
            list->parse.Poznamka_Minuta = minuta;
            strncpy(list->parse.Poznamka_T, cast4, sizeof(list->parse.Poznamka_T) - 1);
            strncpy(list->parse.Poznamka_ID, cast1, sizeof(list->parse.Poznamka_ID) - 1);
        }

        list->dalsi2 = NULL;

        if (!head) {
            head = list;
        } else {
            tail->dalsi2 = list;
        }
        tail = list;
        i++;
    }


    *prvy = head;
    printf("M: Nacitalo sa %d zaznamov.\n", i);
}

void e(char **d, int counter2) {
    int i;
    if (d == NULL) {
        printf("E: Polia nie su vytvorene.\n");
        return;
    }

    char searchWord[128];
    getchar();

    fgets(searchWord, sizeof(searchWord), stdin);
    searchWord[strcspn(searchWord, "\n")] = '\0'; 

    int found = 0;
    for (i = 0; i < counter2; i++) {
        if (strstr(d[i], searchWord) != NULL) {
            printf("%s", d[i]);
            found = 1;
        }
    }
}
void w(char ***c, double ***x, char ***d, int *counter2) {
    int i, j, counter = 0;

    if (*d == NULL) {
        printf("W: Polia nie su vytvorene.\n");
        return;
    }

    char ID[128];
    scanf("%s", ID);

    for (i = 0; i < *counter2; i++) {
        if (strcmp(ID, (*c)[i]) == 0) {
            counter++;
            free((*x)[i]);
            free((*c)[i]);
            free((*d)[i]);
            for (j = i; j < *counter2 - 1; j++) {
                (*x)[j] = (*x)[j + 1];
                (*c)[j] = (*c)[j + 1];
                (*d)[j] = (*d)[j + 1];
            }
            (*counter2)--;
            i--;
        }
    }

    *x = realloc(*x, (*counter2) * sizeof(double *));
    *c = realloc(*c, (*counter2) * sizeof(char *));
    *d = realloc(*d, (*counter2) * sizeof(char *));

    printf("W: Vymazalo sa : %d zaznamov !\n", counter);
}

void h(FILE *fr, FILE *frr, FILE *frrr ) {
	if(fr == NULL || frr == NULL || frrr == NULL){
		printf("H: Neotvoreny subor.\n");
	}else{
	FILE *frr = fopen("string.txt", "r");
    FILE *frrr = fopen("parse.txt", "r");
    FILE *fr = fopen("data.txt", "r");
	
    char c;
    int counts[128] = {0}, i; 
  

    if (frr == NULL) {
        printf("H: Neotvoreny subor.\n");
        return;
    }

    while (fscanf(frr, "%c", &c) != EOF) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            counts[(int)c]++; 
        }
    }

    fclose(frr);

   
    for (i = 'A'; i <= 'Z'; i++) {
        if (counts[i] > 0) {
            printf("%c : %d\n", i, counts[i]);
        }
    }


    for (i = 'a'; i <= 'z'; i++) {
        if (counts[i] > 0) {
            printf("%c : %d\n", i, counts[i]);
        }
    }
    for (i = '0'; i <= '9'; i++) {
        if (counts[i] > 0) {
            printf("%c : %d\n", i, counts[i]);
        }
    }
    }
}
void q(char ***c, double ***x, char ***d, int *counter2) {
    int i;
    if (*d == NULL || *c == NULL || *x == NULL) {
        printf("Q: Polia nie su vytvorene.\n");
        return;
    }

    int cislo;
    double a, b, g, e;
    char ID[128];
    char zaznam[400];

    scanf("%d", &cislo);
    scanf("%s", ID);
    scanf("%lf %lf %lf %lf", &a, &b, &g, &e);
    
    getchar(); 
    fgets(zaznam, sizeof(zaznam), stdin); 
    zaznam[strcspn(zaznam, "\n")] = '\0'; 

    strcat(zaznam, "\n");

    int index = cislo - 1;
    if (index > *counter2) {
        index = *counter2; 
    }

    char **new_c = realloc(*c, (*counter2 + 1) * sizeof(char *));
    double **new_x = realloc(*x, (*counter2 + 1) * sizeof(double *));
    char **new_d = realloc(*d, (*counter2 + 1) * sizeof(char *));  
    *c = new_c;
    *x = new_x;
    *d = new_d;
    (*x)[*counter2] = malloc(4 * sizeof(double));
    if (index < *counter2) {
        for (i = *counter2; i > index; i--) {
            (*c)[i] = (*c)[i - 1];
            (*d)[i] = (*d)[i - 1];
            (*x)[i][0] = (*x)[i - 1][0];
            (*x)[i][1] = (*x)[i - 1][1];
            (*x)[i][2] = (*x)[i - 1][2];
            (*x)[i][3] = (*x)[i - 1][3];
        }
    }

    (*c)[index] = strdup(ID); 
    (*d)[index] = strdup(zaznam);  
    (*x)[index][0] = a;
    (*x)[index][1] = b;
    (*x)[index][2] = g;
    (*x)[index][3] = e;

    *counter2 += 1;
}

void v1(FILE **fr, FILE **frr, FILE **frrr){
	*frr = fopen("string.txt", "r");
    *frrr = fopen("parse.txt", "r");
    *fr = fopen("data.txt", "r");
    if (fr == NULL || frr == NULL || frrr == NULL) {
        printf("V1: Neotvorene txt subory.\n");
        return;
    }

    int a, b, c, counter=0;
    double d;
    char line[400];
    int i;
    char string[50];
  	while ((fscanf(*fr, "%d %d %d %lf", &a, &b, &c, &d) != EOF) && (fscanf(*frr, "%s", string) != EOF) && (fgets(line, sizeof(line), *frrr) != NULL)) {
    printf("ID. mer. modulu: %s\n", string);
    printf("Hodnota 1: %d\n", c);
   	if(d==0){
       		printf("Hodnota 2: %.1lf\n", d);
       	}else{
       		printf("Hodnota 2: %g\n", d);
       	}
    printf("Poznamka: %s\n", line);	
		}
	
}

void v2(char **c, double **x, char **d, int counter2) {
	
	if (d == NULL) {
        printf("V2: Nenaplnene polia.\n");
        return;
    }
	int i;
    for (i = 0; i < counter2; i++) {
        printf("ID. mer. modulu: %s\n", c[i]);
       	printf("Hodnota 1: %d\n", (int)x[i][2]);
       	if(x[i][3]==0){
       		printf("Hodnota 2: %.1lf\n", x[i][3]);
       	}else{
       		printf("Hodnota 2: %g\n", x[i][3]);
       	}
        printf("Poznamka: %s\n", d[i]);
    }
}

void n(char ***c_out, double ***x_out, char ***d_out, int *counter2_out, FILE *fr,FILE *frr, FILE *frrr ) {
     if (fr == NULL || frr == NULL || frrr == NULL) {
        printf("N: Neotvoreny subor.\n");
        return;
    }
	rewind(fr);
	rewind(frr);
	rewind(frrr);
    int counter = 0, i;
    if (*c_out) {
        for (i = 0; i < *counter2_out; i++) {
            free((*c_out)[i]);
        }
        free(*c_out);
        *c_out = NULL;
    }

    if (*x_out) {
        for (i = 0; i < *counter2_out; i++) {
            free((*x_out)[i]);
        }
        free(*x_out);
        *x_out = NULL;
    }

    if (*d_out) {
        for (i = 0; i < *counter2_out; i++) {
            free((*d_out)[i]);
        }
        free(*d_out);
        *d_out = NULL;
    }

    int counter2 = 0;
    int counter1 = 0;
    counter = 0;
    int a, b, g;
    char string[128];
    char line[400];
    double e;

    while (fscanf(fr, "%d %d %d %lf", &a, &b, &g, &e) != EOF) {
        counter2++;
    }
    rewind(fr);

    double **x = malloc(counter2 * sizeof(double *));
    for (i = 0; i < counter2; i++) {
        x[i] = malloc(4 * sizeof(double));
        fscanf(fr, "%lf %lf %lf %lf", &x[i][0], &x[i][1], &x[i][2], &x[i][3]);
    }

    while (fscanf(frr, "%s", string) != EOF) {
        counter1++;
    }
    rewind(frr);

    char **c = malloc(counter1 * sizeof(char *));
    for (i = 0; i < counter1; i++) {
        fscanf(frr, "%s", string);
        c[i] = strdup(string);
    }

    while (fgets(line, sizeof(line), frrr) != NULL) {
        counter++;
    }
    rewind(frrr);

    char **d = malloc(counter * sizeof(char *));
    for (i = 0; i < counter; i++) {
        fgets(line, sizeof(line), frrr);
        d[i] = strdup(line);
    }

    *c_out = c;
    *x_out = x;
    *d_out = d;
    *counter2_out = counter2;
}
void v3(STRING **prvy) {
	if(*prvy==NULL){
		printf("V3: Nenaplneny spajany zoznam.\n");
	}
    STRING *sucasny = *prvy;

    while (sucasny) {
        printf("ID. mer. modulu: %s\n", sucasny->id);
        printf("Hodnota 1: %d\n", sucasny->data.Hodnota_1);
        if (sucasny->data.Hodnota_2 == 0) {
            printf("Hodnota 2: %.1lf\n", sucasny->data.Hodnota_2);
        } else {
            printf("Hodnota 2: %g\n", sucasny->data.Hodnota_2);
        }
        printf("Poznamka ID: %s\n", sucasny->parse.Poznamka_ID);
        printf("Poznamka C: %d : %d => %g\n", sucasny->parse.Poznamka_Hodina, sucasny->parse.Poznamka_Minuta, sucasny->parse.Poznamka_N1);
        printf("Poznamka T: %s\n", sucasny->parse.Poznamka_T);
        printf("\n");
        sucasny = sucasny->dalsi2;
        
    }
    sucasny = NULL;
}
void k(char **c, double **x, char **d, int counter2, FILE *fr,FILE *frr, FILE *frrr, STRING **prvy) {
	 if (prvy == NULL || *prvy == NULL) {
        return;
    }
    STRING *aktualny = *prvy; 
    STRING *nasledujuci;

    while (aktualny != NULL) {
        nasledujuci = aktualny->dalsi2; 
        free(aktualny);                
        aktualny = nasledujuci;         
    }

    *prvy = NULL; 

    int i;
    if (c != NULL) {
        for (i = 0; i < counter2; i++) {
            if (c[i] != NULL) {
                free(c[i]);
            }
        }
        free(c);
    }

    if (x != NULL) {
        for (i = 0; i < counter2; i++) {
            if (x[i] != NULL) {
                free(x[i]);
            }
        }
        free(x);
    }

    if (d != NULL) {
        for (i = 0; i < counter2; i++) {
            if (d[i] != NULL) {
                free(d[i]);
            }
        }
        free(d);
    }
    fclose(fr);
    fclose(frr);
    fclose(frrr);
}
void ine(){
	printf("V: Nespravne volba vypisu.\n");
}

int main() {
	FILE *fr=NULL, *frr=NULL, *frrr=NULL;
    char **c=NULL, **d=NULL, znak;
    double **x=NULL;
     int counter2 = 0, cislo, is_opened = 0;
	STRING *list = NULL;
    while (1) {
        scanf(" %c", &znak);
        if (znak == 'n') {
            n(&c, &x, &d, &counter2, fr, frr, frrr);
        } else if (znak == 'v') {
        	scanf("%d", &cislo);
        	if(cislo!=2 && cislo!=1 && cislo!=3){
        		ine();
        	}
        	if(cislo==2){
        	v2(c, x, d, counter2);
			}if(cislo==3){
        	v3(&list);
			}if(cislo==1){
				v1(&fr, &frr, &frrr);
				}
        } else if (znak == 'q') {	
            q(&c, &x, &d, &counter2);
        } else if(znak=='k') {
        	k(c, x, d, counter2, fr, frr, frrr, &list);
        	return 0;
        }else if(znak=='w'){
        	w(&c, &x, &d,&counter2);
		}else if(znak=='e'){
			e(d, counter2);
		}else if(znak=='h'){
			h(fr, frr, frrr);
		} else if(znak=='m'){
			m(&list, fr, frr, frrr);
		}else if(znak=='s'){
			s(&list );
		}else if(znak=='a'){
			a(&list );
		}else if(znak=='d'){
			vymen(&list);
		}
    }
    return 0;
}

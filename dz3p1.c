#include <stdio.h>
#include <stdlib.h>

typedef struct elem1{
    int index;
    float x, y, rad;
} Elem1;

Elem1 *initElems(int *num){
    Elem1 *elems = malloc(sizeof(Elem1) * (*num));
    for(int i = 0; i<(*num); i++){
        elems[i].index = i+1;
    }
    return elems;
}

int *initEdges(){
    int *edges = malloc(sizeof(int));
    return edges;
}

int *initIndices(int *num){
    int *indices = malloc(sizeof(int) * (*num + 1));
    for(int i = 0; i < *num+1; i++){
        indices[i] = 0;
    }
    return indices;
}

void addElem(Elem1 **elems, int **indices, int index, float x, float y, float rad, int *num){
    *elems = realloc((*elems), sizeof(Elem1) * (++(*num)));
    Elem1 elem;
    elem.index = (index);
    elem.x = x, elem.y = y, elem.rad = rad;
    (*elems)[(*num) - 1] = elem;
    *indices = realloc((*indices), sizeof(int) * (*num + 1));
    (*indices)[*num] = (*indices)[*num-1];
}

void removeElem(int ind, Elem1 **elems, int **indices, int **edges, int *num, int *branch){
    int id = 0;
    for(int i = 0; i < (*num); i++){
        if (ind == (*elems)[i].index) {
            id = i;
            break;
        }
    }
    int numofbranches = (*indices)[id+1] - (*indices)[id];
    for(int i = 0; i < *num; i++){
        for(int j = (*indices)[i]; j < (*indices)[i+1]; j++){
            if ((*edges)[j] == ind){
                for(int k = j; k < *branch - 1; k++){
                    (*edges)[k] = (*edges)[k+1];
                }
                *edges = realloc((*edges), sizeof(int) * (--(*branch)));
                for(int k = i + 1; k < *num+1; k++){
                    (*indices)[k] --;
                }
            }
        }
    }
    for(int i = (*indices)[id]; i < *branch - numofbranches; i++){
        (*edges)[i] = (*edges)[i + numofbranches];
    }
    *edges = realloc((*edges), sizeof(int) * (*branch - numofbranches));
    *branch -= numofbranches;
    for(int i = id+1; i < *num+1; i++){
        (*indices)[i] = (*indices)[i] - numofbranches;
    }
    for(int i = id; i < *num; i++){
        (*indices)[i] = (*indices)[i+1];
    }
    *indices = realloc((*indices), sizeof(int) * (*num));
    for(int i = id; i < *num; i++){
        (*elems)[i] = (*elems)[i+1];
    }
    *elems = realloc((*elems), sizeof(Elem1) * (--(*num)));
}

void addBranch(int ind1, int ind2, int **indices, int **edges, Elem1 **elems, int *num, int *branch){
    int id = 0;
    for(int i = 0; i < (*num); i++){
        if (ind1 == (*elems)[i].index) {
            id = i;
            break;
        }
    }
    *edges = realloc(*edges, (++(*branch)) * sizeof(int));
    for(int i = *branch - 1; i > (*indices)[id+1]; i--){
        (*edges)[i] = (*edges)[i-1];
    }
    (*edges)[(*indices)[id+1]] = ind2;
    for(int i = id+1; i < *num + 1; i++){
        (*indices)[i] ++;
    }
}

void removeBranch(int ind1, int ind2, int **indices, int **edges, Elem1 **elems, int *num, int *branch){
    int id = 0;
    for(int i = 0; i < (*num); i++){
        if (ind1 == (*elems)[i].index) {
            id = i;
            break;
        }
    }
    int id2 = 0;
    for(int i = (*indices)[id]; i < (*indices)[id+1]; i++){
        if((*edges)[i] == ind2){
            id2 = i;
            break;
        }
    }
    for(int i = id2; i < (*branch) - 1; i++){
        (*edges)[i] = (*edges)[i+1];
    }
    (*edges) = realloc((*edges), (--(*branch)) * sizeof(int));
    for(int i = id+1; i < *num + 1; i++){
        (*indices)[i] --;
    }
}

void printGraph(Elem1 **elems, int **indices, int **edges, int *num){
    for(int i = 0; i < *num; i++){
        printf("%d ", (*elems)[i].index);
        for(int j = (*indices)[i]; j < (*indices)[i+1]; j++){
            printf("-> %d ", (*edges)[j]);
        }
        putchar('\n');
    }
}

void freeGraph(Elem1 **elems, int **indices, int **edges){
    free(*edges);
    free(*indices);
    free(*elems);
}

int *detonated(Elem1 **graph, int **edges, int **indices, int *cnt, int mine, int num){
    int *detonated = malloc(sizeof(int) * num);
    int stackcnt = 1;
    int *stack = malloc(sizeof(int));
    stack[0] = mine;
    while(stackcnt){
        int current = stack[--stackcnt];
        int flagdetonation = 0;
        for(int j = 0; j < *cnt; j++){
            if(detonated[j] == current){
                flagdetonation = 1;
                break;
            }
        }
        if (flagdetonation == 0){
            detonated[*cnt] = current;
            (*cnt) ++;
            int id = 0;
            for(int i = 0; i < num; i++){
                if(current == (*graph)[i].index){
                    id = i;
                    break;
                }
            }
            for(int i = (*indices)[id]; i < (*indices)[id+1]; i++){
                stack = realloc(stack, sizeof(int) * (++stackcnt));
                stack[stackcnt - 1] = (*edges)[i];
            }
        }
    }
    free(stack);
    return detonated;
}

int main() {
    while (1){
        printf("----- M E N I -----\n");
        printf("Odaberite zeljenu opciju:\n");
        printf("0: Terminacija programa.\n");
        printf("1: Prvi zadatak.\n");
        printf("2: Drugi zadatak.\n");
        printf("Vas izbor:");
        int zadatak;
        scanf("%d", &zadatak);
        while (zadatak < 0 || zadatak > 2) {
            printf("Neadekvatan unos, unesite ispravan broj:");
            scanf("%d", &zadatak);
        }
        if(zadatak == 0) break;
        else if(zadatak == 1){
            printf("\nPRVI ZADATAK\n");
            int flaginit = 0;
            Elem1 *graph;
            int *indices, *edges, num = 0, branch = 0;
            while(1){
                printf("Odaberite zeljenu opciju:\n");
                printf("0: Povratak na glavni meni.\n");
                printf("1: Inicijalizacija grafa.\n");
                printf("2: Dodavanje cvora u graf.\n");
                printf("3: Brisanje cvora iz grafa.\n");
                printf("4: Dodavanje grane u graf.\n");
                printf("5: Uklanjanje grane iz grafa.\n");
                printf("6: Ispis grafa.\n");
                printf("Vas izbor:");
                int zad1;
                scanf("%d", &zad1);
                while (zad1 < 0 || zad1 > 6) {
                    printf("Neadekvatan unos, unesite ispravan broj:");
                    scanf("%d", &zad1);
                }
                if (zad1 == 0 && flaginit == 0) break;
                else if(zad1 == 0 && flaginit > 0){
                    freeGraph(&graph, &indices, &edges);
                    break;
                }
                else if(zad1 == 1){
                    printf("Unesite dimenziju grafa:");
                    scanf("%d", &num);
                    graph = initElems(&num);
                    edges = initEdges();
                    indices = initIndices(&num);
                    flaginit = 1;
                    printf("Uspesno unete dimenzije grafa!\n");
                }
                else if(zad1 == 2 && flaginit > 0){
                    printf("Unesite indeks elementa koji dodajete:");
                    int index;
                    scanf("%d", &index);
                    addElem(&graph, &indices, index, 0, 0, 0, &num);
                    printf("Uspesno dodat cvor u graf!\n");
                }
                else if(zad1 == 3 && flaginit > 0){
                    printf("Unesite indeks elementa koji brisete:");
                    int index, flagexist = 0;
                    scanf("%d", &index);
                    for(int i = 0; i < num; i++){
                        if(index == graph[i].index){
                            flagexist++;
                            break;
                        }
                    }
                    if (flagexist == 1){
                        removeElem(index, &graph, &indices, &edges, &num, &branch);
                        printf("Uspesno obrisan cvor!\n");
                    }
                    else{
                        printf("Uneli ste nepostojeci cvor!\n");
                    }
                }
                else if(zad1 == 4 && flaginit > 0){
                    printf("Unesite indeks polaznog i zavrsnog cvora grane:");
                    int ind1, ind2, flagexist = 0;
                    scanf("%d %d", &ind1, &ind2);
                    for(int i = 0; i < num; i++){
                        if(ind1 == graph[i].index || ind2 == graph[i].index) flagexist++;
                    }
                    if (flagexist == 2){
                        addBranch(ind1, ind2, &indices, &edges, &graph, &num, &branch);
                        printf("Uspesno dodata grana!\n");
                    }
                    else printf("Napravili ste gresku prilikom unosa.\n");
                }
                else if (zad1 == 5 && flaginit > 0){
                    printf("Unesite indeks polaznog i zavrsnog cvora grane:");
                    int ind1, ind2, flagexist = 0;
                    scanf("%d %d", &ind1, &ind2);
                    for(int i = 0; i < num; i++){
                        if(ind1 == graph[i].index || ind2 == graph[i].index) flagexist++;
                    }
                    if (flagexist == 2){
                        removeBranch(ind1, ind2, &indices, &edges, &graph, &num, &branch);
                        printf("Uspesno obrisana grana!\n");
                    }
                    else printf("Napravili ste gresku prilikom unosa.\n");
                }
                else if(zad1 == 6 && flaginit > 0){
                    printf("Izgled vaseg grafa:\n");
                    printGraph(&graph, &indices, &edges, &num);
                }
                else printf("Niste inicijalizovali graf!\n");
            }
        }
        else{
            printf("\nDRUGI ZADATAK\n");
            int flaginit = 0;
            Elem1 *graph;
            int *indices, *edges, num = 0, branch = 0;
            while(1){
                printf("Odaberite zeljenu opciju:\n");
                printf("0: Povratak na glavni meni.\n");
                printf("1: Inicijalizacija grafa iz datoteke.\n");
                printf("2: Pronalazenje efikasnosti zadate mine, uz ispis detoniranih mina.\n");
                printf("3: Pronalazenje mine najvece efikasnosti.\n");
                printf("4: Eksplozija rakete.\n");
                printf("5: Povrsina eksplozije prouzrokovana minom najvece efikasnosti.\n");
                printf("Vas izbor:");
                int zad2;
                scanf("%d", &zad2);
                while(zad2 < 0 || zad2 > 5){
                    printf("Neadekvatan unos, unesite ispravan broj:");
                    scanf("%d", &zad2);
                }
                if(zad2 == 0 && flaginit == 0) break;
                else if(zad2 == 0 && flaginit > 0){
                    freeGraph(&graph, &indices, &edges);
                    break;
                }
                else if(zad2 == 1){
                    flaginit = 1;
                    graph = initElems(&num);
                    indices = initIndices(&num);
                    edges = initEdges();
                    printf("Unesite ime datoteke iz koje citate podatke:");
                    char filename[100];
                    scanf("%s", filename);
                    FILE *in;
                    if(!(in = fopen(filename, "r"))){
                        printf("Uneli ste ime nepostojeceg fajla, terminacija programa.");
                        return 0;
                    }
                    int n;
                    fscanf(in, "%d", &n);
                    for(int i = 0; i < n; i++){
                        float x,y,rad;
                        fscanf(in, "%f %f %f", &x, &y, &rad);
                        addElem(&graph, &indices, num+1, x, y, rad, &num);
                    }
                    for(int i = 0; i < num; i++){
                        for(int j = 0; j < num; j++){
                            if(i != j){
                                float dist = (graph[i].x - graph[j].x)*(graph[i].x - graph[j].x) + (graph[i].y - graph[j].y)*(graph[i].y - graph[j].y);
                                float radius = graph[i].rad * graph[i].rad;
                                if(radius > dist){
                                    addBranch(graph[i].index, graph[j].index, &indices, &edges, &graph, &num, &branch);
                                }
                            }
                        }
                    }
                    printf("Uspesan unos iz fajla!\n");
                }
                else if(zad2 == 2 && flaginit > 0){
                    printf("Unesite indeks mine koju zelite da detonirate:");
                    int mine, flagexist = 0;
                    scanf("%d", &mine);
                    for(int i = 0; i < num; i++){
                        if(mine == graph[i].index){
                            flagexist = 1;
                            break;
                        }
                    }
                    if (flagexist == 1){
                        int cnt = 0;
                        int *detonatedl = detonated(&graph, &edges, &indices, &cnt, mine, num);
                        printf("Efikasnost mine %d: %d\n", mine, cnt);
                        printf("Detonirane mine:");
                        for(int i = 0; i < cnt; i++){
                            printf(" %d", detonatedl[i]);
                        }
                        putchar('\n');
                        free(detonatedl);
                    }
                    else{
                        printf("Uneli ste nepostojeci indeks!\n");
                    }
                }
                else if(zad2 == 3 && flaginit > 0){
                    int detonated_final[num];
                    int cntf = 0, indexf;
                    for(int i = 0; i < num; i++){
                        int mine = graph[i].index, cnt = 0;
                        int *detonatedl = detonated(&graph, &edges, &indices, &cnt, mine, num);
                        if(cnt > cntf){
                            cntf = cnt;
                            for(int j = 0; j < cntf; j++){
                                detonated_final[j] = detonatedl[j];
                            }
                            indexf = mine;
                        }
                        free(detonatedl);
                    }
                    printf("Mina najvece efikasnosti je %d.\nNjena efikasnost iznosi %d.\n", indexf, cntf);
                    printf("Detonirane mine:");
                    for(int i = 0; i < cntf; i++){
                        printf(" %d", detonated_final[i]);
                    }
                    putchar('\n');
                }
                else if(zad2 == 4 && flaginit > 0){
                    printf("Unesite koordinate i radijus rakete:");
                    float xr, yr, radr;
                    scanf("%f %f %f", &xr, &yr, &radr);
                    int index = num+1;
                    addElem(&graph, &indices, index, xr, yr, radr, &num);
                    for(int i = 0; i < num - 1; i++){
                        float radius = radr * radr;
                        float dist = (xr - graph[i].x) * (xr - graph[i].x) + (yr - graph[i].y) * (yr - graph[i].y);
                        if(radius > dist){
                            addBranch(num, (i+1), &indices, &edges, &graph, &num, &branch);
                        }
                    }
                    int cnt = 0, mine = num;
                    int *detonatedl = detonated(&graph, &edges, &indices, &cnt, mine, num);
                    printf("Broj detoniranih mina: %d\n", cnt-1);
                    printf("Indeksi detoniranih mina:");
                    for(int i = 1; i < cnt; i++){
                        printf(" %d", detonatedl[i]);
                    }
                    putchar('\n');
                    removeElem(num, &graph, &indices, &edges, &num, &branch);
                    free(detonatedl);
                }
                else if(zad2 == 5 && flaginit > 0){
                    int istiindeksi[num];
                    int brojistih = 0;
                    int detonated_final[num];
                    int cntf = 0, indexf;
                    for(int i = 0; i < num; i++) {
                        int mine = graph[i].index, cnt = 0;
                        int *detonatedl = detonated(&graph, &edges, &indices, &cnt, mine, num);
                        if (cnt > cntf) {
                            cntf = cnt;
                            for (int j = 0; j < cntf; j++) {
                                detonated_final[j] = detonatedl[j];
                            }
                            indexf = mine;
                            brojistih = 1;
                            istiindeksi[brojistih - 1] = mine;
                        } else if (cnt == cntf) {
                            brojistih++;
                            istiindeksi[brojistih - 1] = mine;
                        }
                        free(detonatedl);
                    }
                    float maxr = 0;
                    int maxid = 0;
                    if(brojistih != 1){
                        for(int i = 0; i<brojistih; i++){
                            int ind = istiindeksi[i];
                            int id;
                            for(int j = 0; j < num; j++){
                                if(ind == graph[j].index){
                                    id = j;
                                    break;
                                }
                            }
                            if(graph[id].rad > maxr) {
                                maxid = id;
                                maxr = graph[id].rad;
                            }
                        }
                    }
                    float povrsina_preseka;
                    if(brojistih == 1){
                        float minx = 0, maxx = 0, miny = 0, maxy = 0;
                        for(int i = 0; i < cntf; i++){
                            int index = detonated_final[i];
                            int id;
                            for(int j = 0; j < num; j++){
                                if(index == graph[j].index){
                                    id = j;
                                    break;
                                }
                            }
                            if((graph[id].x + graph[id].rad) > maxx) maxx = graph[id].x + graph[id].rad;
                            if((graph[id].x - graph[id].rad) < minx) minx = graph[id].x - graph[id].rad;
                            if((graph[id].y + graph[id].rad) > maxy) maxy = graph[id].y + graph[id].rad;
                            if((graph[id].y - graph[id].rad) < miny) miny = graph[id].y - graph[id].rad;
                        }
                        float povrsina = (maxx-minx) * (maxy - miny);
                        int dots = 0;
                        for(int i = 0; i < 100000; i++){
                            float xrand = minx + ((float)rand() / (float)RAND_MAX) * (maxx-minx);
                            float yrand = miny + ((float)rand() / (float)RAND_MAX) * (maxy - miny);
                            for(int j = 0; j < cntf; j++){
                                int index = detonated_final[j]-1;
                                float dist = (graph[index].x - xrand) * (graph[index].x - xrand) + (graph[index].y - yrand) * (graph[index].y - yrand);
                                float radius = graph[index].rad * graph[index].rad;
                                if(radius > dist){
                                    dots++;
                                    break;
                                }
                            }
                        }
                        float percentage = dots / 100000.0;
                        povrsina_preseka = povrsina * percentage;
                    }
                    else{
                        int mine = graph[maxid].index, cnt = 0;
                        int *detonatedl = detonated(&graph, &edges, &indices, &cnt, mine, num);
                        float minx = 0, maxx = 0, miny = 0, maxy = 0;
                        for(int i = 0; i < cnt; i++){
                            int index = detonatedl[i];
                            int id;
                            for(int j = 0; j < num; j++){
                                if(index == graph[j].index){
                                    id = j;
                                    break;
                                }
                            }
                            if((graph[id].x + graph[id].rad) > maxx) maxx = graph[id].x + graph[id].rad;
                            if((graph[id].x - graph[id].rad) < minx) minx = graph[id].x - graph[id].rad;
                            if((graph[id].y + graph[id].rad) > maxy) maxy = graph[id].y + graph[id].rad;
                            if((graph[id].y - graph[id].rad) < miny) miny = graph[id].y - graph[id].rad;
                        }
                        float povrsina = (maxx-minx) * (maxy - miny);
                        int dots = 0;
                        for(int i = 0; i < 100000; i++){
                            float xrand = minx + ((float)rand() / (float)RAND_MAX) * (maxx-minx);
                            float yrand = miny + ((float)rand() / (float)RAND_MAX) * (maxy - miny);
                            for(int j = 0; j < cntf; j++){
                                int index = detonatedl[j]-1;
                                float dist = (graph[index].x - xrand) * (graph[index].x - xrand) + (graph[index].y - yrand) * (graph[index].y - yrand);
                                float radius = graph[index].rad * graph[index].rad;
                                if(radius > dist){
                                    dots++;
                                    break;
                                }
                            }
                        }
                        float percentage = dots / 100000.0;
                        povrsina_preseka = povrsina * percentage;
                        free(detonatedl);
                    }
                    printf("Povrsina preseka iznosi %f.\n", povrsina_preseka);
                }
                else printf("Niste inicijalizovali graf!\n");
            }
        }
    }
    return 0;
}
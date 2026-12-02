#include <stdio.h>
#include <string.h>
#include <stdlib.h>
char Op[20];
int point,num_aut,out;
int i=0,startpoint,endpoint,t,k,newend=0;
int mac_temp[513];
// FIX: il percorso puo' avere tante tappe quante sono le stazioni: l'array cresce con loro
int *percorso = NULL;
int n_stazioni = 0, cap_percorso = 0;
int max = -1;

struct stat {
    int distance;
    int mac[513];
    int tail;
    int super;
    int level;
    int limit;
    char color; //RED=R; Nero=B;
    struct stat*left;
    struct stat*right;
    struct stat*father;
};
typedef struct stat*station;
station top = NULL;

//search generale
station search(station T, int d){
    if(T==NULL||T->distance==d){
        return T;
    }
    if(T->distance<d)
        return search(T->right,d);
    else
        return search(T->left,d);
}

station MIN(station x){
    while (x->left!=NULL){
        x=x->left;
    }
    return x;
}
station MAX(station x){
    while (x->right!=NULL){
        x=x->right;
    }
    return x;
}

station successore(station node){
    station temp=NULL;
    if(node->right!=NULL){
        return MIN(node->right);
    }
    temp=node->father;
    while(temp!=NULL&&node==temp->right){
        node=temp;
        temp=temp->father;
    }
    return temp;
}

station predecessore(station node){
    station temp=NULL;
    if(node->left!=NULL){
        return MAX(node->left);
    }
    temp=node->father;
    while(temp!=NULL&&node==temp->left){
        node=temp;
        temp=temp->father;
    }
    return temp;
}

void left_rotate(station* T,station x){
    station temp=NULL;
    if(x!=NULL) {
        temp = x->right;
        x->right = temp->left;
        if (temp->left != NULL) {
            temp->left->father = x;
        }
        temp->father = x->father;
        if (x->father == NULL) {
            *T = temp;
        } else if (x == x->father->left) {
            x->father->left = temp;
        } else {
            x->father->right = temp;
        }
        temp->left = x;
        x->father = temp;
    }
}
void right_rotate(station* T,station x){
    station temp=NULL;
    if(x!=NULL) {
        temp = x->left;
        x->left = temp->right;
        if (temp->right != NULL) {
            temp->right->father = x;
        }
        temp->father = x->father;
        if (x->father == NULL) {
            *T = temp;
        } else if (x == x->father->right) {
            x->father->right = temp;
        } else {
            x->father->left = temp;
        }
        temp->right = x;
        x->father = temp;
    }
}

void add_fixup(station *T,station x){
    station temp=NULL;
    if(x!=NULL&&x->father!=NULL&&x->father->father!=NULL) {
        while (x != *T && (x->father)->color == 'R') {
            if (x->father == (x->father->father)->left) {
                temp = (x->father->father)->right;
                if (temp && temp->color == 'R') {
                    x->father->color = 'B';
                    temp->color = 'B';
                    x->father->father->color = 'R';
                    x = x->father->father;
                } else if (x == x->father->right) {
                    x = x->father;
                    left_rotate(T, x);
                } else {
                    x->father->color = 'B';
                    x->father->father->color = 'R';
                    right_rotate(T, x->father->father);
                }
            } else if (x->father == (x->father->father)->right) {
                temp = (x->father->father)->left;
                if (temp && temp->color == 'R') {
                    x->father->color = 'B';
                    temp->color = 'B';
                    x->father->father->color = 'R';
                    x = x->father->father;
                } else if (x == x->father->left) {
                    x = x->father;
                    right_rotate(T, x);
                } else {
                    x->father->color = 'B';
                    x->father->father->color = 'R';
                    left_rotate(T, x->father->father);
                }
            }
        }
    }
    (*T)->color='B';
}

void add_station(station *head,station new)
{station temp = NULL;
    station cur = *head;
    while (cur != NULL) {
        temp = cur;
        if (new->distance < cur->distance)
            cur = cur->left;
        else
            cur = cur->right;
    }
    new->father = temp;
    if (temp == NULL) {
        *head = new;
    } else if (new->distance < temp->distance)
        temp->left = new;
    else
        temp->right = new;
    new->left=NULL;
    new->right=NULL;
    new->color='R';
    add_fixup(head,new);
}

void transplant(station* T,station u,station v){
    // FIX: il collegamento va aggiornato anche quando v e' NULL (u senza figli),
    // altrimenti il padre continua a puntare a un nodo che viene liberato
    if (u->father == NULL)
        *T = v;
    else {
        if (u == u->father->left) {
            u->father->left = v;
        } else {
            u->father->right = v;
        }
    }
    if (v != NULL && u != NULL)
        v->father = u->father;
}

// FIX: un figlio NULL conta come nero (e' una foglia dell'albero rosso-nero)
#define NERO(n) ((n) == NULL || (n)->color == 'B')

void delete_fixup(station *T,station x){
    station y = NULL;
    if((x!=NULL)) {
        while ((x != *T) && x->color == 'B') {
            if (x == x->father->left) {
                y = x->father->right;
                if (y != NULL && y->color == 'R') {
                    y->color = 'B';
                    x->father->color = 'R';
                    left_rotate(T, x->father);
                    y = x->father->right;
                }
                // FIX: prima, con figli NULL, nessun caso veniva eseguito e x non cambiava (ciclo infinito)
                if (y == NULL || (NERO(y->left) && NERO(y->right))) {
                    if (y != NULL) y->color = 'R';
                    x = x->father;
                } else {
                    if (NERO(y->right)) {
                        y->left->color = 'B';
                        y->color = 'R';
                        right_rotate(T, y);
                        y = x->father->right;
                    }
                    y->color = x->father->color;
                    x->father->color = 'B';
                    if (y->right != NULL) y->right->color = 'B';
                    left_rotate(T, x->father);
                    x = *T;
                }
            } else {
                y = x->father->left;
                if (y != NULL && y->color == 'R') {
                    y->color = 'B';
                    x->father->color = 'R';
                    right_rotate(T, x->father);
                    y = x->father->left;
                }
                if (y == NULL || (NERO(y->right) && NERO(y->left))) {
                    if (y != NULL) y->color = 'R';
                    x = x->father;
                } else {
                    if (NERO(y->left)) {
                        y->right->color = 'B';
                        y->color = 'R';
                        left_rotate(T, y);
                        y = x->father->left;
                    }
                    y->color = x->father->color;
                    x->father->color = 'B';
                    if (y->left != NULL) y->left->color = 'B';
                    right_rotate(T, x->father);
                    x = *T;
                }
            }
        }
        x->color='B';
    }
}

void delete(station*head,station node){
    char or_color;
    station temp=NULL;
    station x=NULL;
    temp=node;
    or_color=temp->color;
    if(node!=NULL){
    if(node->left==NULL){
        x=node->right;
        transplant(head,node,node->right);
    }else if(node->right==NULL){
        x=node->left;
        transplant(head,node,node->left);
    }
    else {
        if(node->right!=NULL){
        temp=MIN(node->right);
        or_color=temp->color;
        x=temp->right;
        // FIX: la virgola ignorava il primo controllo; il successore va staccato
        // ogni volta che non e' figlio diretto del nodo da cancellare
        if(temp->father!=NULL&&temp->father!=node){
            transplant(head,temp,temp->right);
            temp->right=node->right;
            temp->right->father=temp;
        }
        else{
            if(x!=NULL)
                x->father=temp;
        }
        if(temp!=NULL) {
            transplant(head, node, temp);
            temp->left = node->left;
            temp->left->father = temp;
            temp->color = node->color;
        }
    }
    }
    if(or_color=='B'&&(x!=NULL)){
        delete_fixup(head,x);
    }
    free(node);
    }
}

void add_car(station node,int car) {
    station temp=node;
    if(car>temp->super){
        temp->super= car;
    }
    temp->tail ++;
    temp->mac[temp->tail] = car;
}

int super_car(int *m,int n) {
    max=0;
    for (i = 0; i<=n; i++) {
        if (m[i] >= max){
            max = m[i];}
    }
    return max;
}

int cancel_car(station node,int car) {
    station temp = NULL;
    temp = node;
    int j=0;
    while ((j<=temp->tail) && (temp->mac[j] != car)) {
        j++;
    }
    // FIX: senza j<=tail si leggeva la cella dopo l'ultima auto e si poteva "rottamare" un'auto inesistente
    if (j <= temp->tail && temp->mac[j] == car) {
        temp->mac[j] = temp->mac[temp->tail];
        temp->tail=temp->tail-1;
        if(car==temp->super){
            temp->super= super_car(temp->mac,temp->tail);
        }
        return 1;
    } else
        return 0;
}


int plan(station started, int start, int end) {
    station temp = NULL,  prec = NULL;
    int r,finale,j;
    if (start < end) {
        temp = started;
        k = 0;
        percorso[k] = end;
        if (temp->distance + temp->super>= end) { //nel caso aggiunge diretta
            k++;
            percorso[k] = start;
            return k;
        } else if (temp->distance+ temp->super < end) { // nel caso non aggiunge diretta
            while ((temp->distance + temp->super < end) && temp->distance != end)
                temp = successore(temp);
            if (temp->distance == end)
                return k;
            else {
                if (temp->distance + temp->super >= end) {
                    k++;
                    percorso[k] = temp->distance;
                    newend = percorso[k];
                }
                while (temp->distance != start) {
                    while ((temp->distance + temp->super < newend) && temp->distance != start)
                        temp = predecessore(temp);
                    if (temp->distance == start) {
                        if (temp->distance + temp->super >= newend) {
                            k++;
                            percorso[k] = start;
                            return k;
                        } else
                            return k;
                    } else {
                        if (temp->distance + temp->super >= newend) {
                            newend = temp->distance;
                            // verifica se può arrivare anche quelli più precedenti
                            k++;
                            percorso[k] = temp->distance;
                            j=k-1;
                            while(percorso[j]<=temp->distance+temp->super&&j>0){
                                j--;
                            }
                            k=j+2;
                            percorso[k] = temp->distance;
                        }
                    }
                    temp = predecessore(temp);
                }
                if (temp->distance == start) {
                    if (temp->distance + temp->super >= newend) {
                        k++;
                        percorso[k] = start;
                        j=k-1;
                        while(percorso[j]<=temp->distance+temp->super&&j>0){
                            j--;
                        }
                        k=j+2;
                        percorso[k] = start;
                        return k;
                    } else
                        return k;
                }
            }
        }
    }
    if (start > end) {
        temp = started;
        temp->level=0;
        prec = predecessore(temp);
        prec->level=-1;
        if (prec->distance != end) {
            while (temp->distance != end) {
                if (temp->distance - temp->super <= prec->distance) {
                    prec = predecessore(prec);
                    while (prec!=NULL&&prec->distance!=end&&temp->distance - temp->super <= prec->distance) {
                        prec = predecessore(prec);
                    }
                    if (prec != NULL) {
                        if (temp->distance - temp->super > prec->distance ) {
                            temp->limit = successore(prec)->distance;
                        }
                        if (temp->distance - temp->super <= prec->distance && prec->distance == end) {
                            temp->limit = end;
                        }
                    } else if (prec == NULL) {
                        if (temp->distance - temp->super <= end) {
                            temp->limit = end;
                        }
                    }
                } else if (temp->distance - temp->super > prec->distance) {
                    temp->limit = temp->distance;
                }
                temp = predecessore(temp);
                prec = predecessore(temp);
                if(prec!=NULL)
                {prec->level = -1;}
            }
        } else if (prec->distance == end) {
            k = 0;
            if (temp->distance - temp->super <= end) {
                percorso[k] = start;
                k++;
                percorso[k] = end;
                return k;
            } else {
                percorso[k]=-1;
                return k;
            }
        }
        temp = started;
        prec = predecessore(temp);
        if (temp->limit != temp->distance) {
            while (temp->distance != end) {
                if (prec->distance != end) {
                    while (prec!=NULL&&prec->distance >= temp->limit) {
                        if (prec->level == -1) {
                            prec->level = temp->level + 1;
                        }
                        prec = predecessore(prec);
                    }
                }
                temp = predecessore(temp);
                prec = predecessore(temp);
            }
        } else {
            percorso[k]=-1;
            return k;
        }
        temp=started;
        while(temp->limit!=end&&temp->distance!=end){
            temp=predecessore(temp);
        }
        if(temp->limit==end){
            finale=temp->level+1;
        } else{
            //
            percorso[k]=-1;
            return k;
        }
        temp = started;
        while (temp->distance != end) {
            if(temp->level==-1){
                percorso[k]=-1;
                return k;
            }
            temp = predecessore(temp);
        }
        k = 0;
        percorso[k] = start;
        for (i = 1; i < finale; i++) {
            k++;
            temp = predecessore(started);
            while (temp->distance != end) {
                if (temp->level == i) {
                    percorso[k] = temp->distance;
                }
                temp = predecessore(temp);
            }
        }
        if (k == finale-1) {
            k++;
            percorso[k] = end;
            for(r=k;r>0;r--){
                while(temp->distance!=percorso[r-1]){
                    temp= successore(temp);
                }
                if(temp->limit>percorso[r]){
                    int flag=temp->level;
                    while(temp->limit>percorso[r]&&temp->level==flag){
                        temp=successore(temp);
                    }
                    percorso[r-1]=temp->distance;
                }
            }
            return k;
        }
    }
    return k;
}


int main() {
    //freopen("OUTPUT.txt","w",stdout);
    while (scanf("%s", Op) != EOF) {
        if (strcmp(Op, "aggiungi-stazione") == 0) {
            if (scanf("%d", &point) != EOF) {
                if (search(top, point) ==NULL){
                    if (scanf("%d", &num_aut) != EOF) {
                        station new_station = NULL;
                        new_station = (station) calloc(1, sizeof(struct stat));
                        if (new_station != NULL) {
                            new_station->distance = point;
                            new_station->super = 0;
                            for (i = 0; i < num_aut; i++) {
                                if (scanf("%d", &mac_temp[i]) != EOF);
                                if (mac_temp[i] > new_station->super) {
                                    new_station->super = mac_temp[i];
                                }
                                new_station->mac[i] = mac_temp[i];
                            }
                            new_station->tail = num_aut - 1;
                            new_station->left = NULL;
                            new_station->right = NULL;
                            new_station->father = NULL;
                            new_station->color='R';
                        }
                        add_station(&top, new_station);
                        n_stazioni++;
                        if (n_stazioni + 2 > cap_percorso) {
                            cap_percorso = 2 * n_stazioni + 2;
                            percorso = realloc(percorso, cap_percorso * sizeof(int));
                        }
                    }
                    printf("aggiunta\n");
                } else {
                    printf("non aggiunta\n");
                }
            }
        }
        if (strcmp(Op, "demolisci-stazione") == 0) {
            if ((scanf("%d", &point) != EOF)) {
                station cancel=NULL;
                cancel= search(top,point);
                if (cancel == NULL) {
                    printf("non demolita\n");
                } else {
                    delete(&top,cancel);
                    n_stazioni--;
                    printf("demolita\n");
                }
            }
        }
        if (strcmp(Op, "aggiungi-auto") == 0) {
            if (scanf("%d", &point) != EOF) {
                if (scanf("%d", &out) != EOF) {
                    station add=NULL;
                    add= search(top,point);
                    if (add== NULL) {
                        printf("non aggiunta\n");
                    } else {
                        add_car(add,out);
                        printf("aggiunta\n");
                    }
                }
            }
        }
        if (strcmp(Op, "rottama-auto") == 0) {
            if (scanf("%d", &point) != EOF) {
                if (scanf("%d", &out) != EOF) {
                    station rot=NULL;
                    rot= search(top,point);
                    if (rot== NULL) {
                        printf("non rottamata\n");
                    } else {
                        if(cancel_car(rot,out)==0){
                            printf("non rottamata\n");
                        }
                        else
                            printf("rottamata\n");
                    }
                }
            }
        }
        if (strcmp(Op, "pianifica-percorso") == 0) {
            if ((scanf("%d", &startpoint) != EOF) && (scanf("%d", &endpoint) != EOF)) {
                //lista stazione non vuota ma non esiste stazione che cerca
                station starting=NULL,ending=NULL;
                starting=search(top, startpoint);
                ending= search(top,endpoint);
                if ((starting== NULL) ||(ending== NULL)) {
                    printf("nessun percorso\n");
                } else {
                    if (startpoint == endpoint)
                        printf("%d\n", startpoint);
                    if (startpoint < endpoint) {
                        k = plan(starting,startpoint,endpoint);
                        if (percorso[k] != startpoint)
                            printf("nessun percorso\n");
                        else {
                            for (t = k; t >0; t--) {
                                printf("%d ", percorso[t]);
                            }
                            t=0;
                            printf("%d\n", percorso[t]);
                        }
                    }
                    if (startpoint > endpoint) {
                        k = plan(starting, startpoint, endpoint);
                        if (percorso[k] != endpoint)
                            printf("nessun percorso\n");
                        else {
                            for (t = 0; t < k; t++) {
                                printf("%d ", percorso[t]);
                            }
                            t=k;
                            printf("%d\n", percorso[t]);
                        }
                    }
                }
            }
        }
    }
}


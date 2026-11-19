#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} DList;

void initList(DList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(DList L) {
    return (L.spt == 0);
}

void nhap(Data *x) {
    printf("Nhap ma sv (nhap <= 0 de dung): ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        getchar();
        fgets(x->hoten, sizeof(x->hoten), stdin);
        if (strlen(x->hoten) > 0 && x->hoten[strlen(x->hoten) - 1] == '\n') {
            x->hoten[strlen(x->hoten) - 1] = '\0';
        }
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void insert_Head(DList *L, Data x) {
    Node *pp;
    pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pHead->prev = pp;
        pp->next = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}

void insert_Tail(DList *L, Data x) {
    Node *pp;
    pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->next = pp;
        pp->prev = L->pTail;
        L->pTail = pp;
    }
    L->spt++;
}

void insert_After(DList *L, Node *q, Data x) {
    Node *pp;
    if (NULL == q) return;
    else {
        pp = (Node *)malloc(sizeof(Node));
        pp->infor = x;
        pp->next = q->next;
        if (q->next != NULL) {
            q->next->prev = pp;
        }
        q->next = pp;
        pp->prev = q;
        if (q == L->pTail) {
            L->pTail = pp;
        }
        L->spt++;
    }
}
Node *search_Ma(DList L, int id) {
    Node *pp = L.pHead;
    while (pp != NULL && pp->infor.masv != id) {
        pp = pp->next;
    }
    return pp;
}

Node *search_Ten(DList L, char name[30]) {
    Node *pp = L.pHead;
    while (pp != NULL && !strstr(pp->infor.hoten, name)) {
        pp = pp->next;
    }
    return pp;
}
void del_Head(DList *L) {
    Node *pp;
    if (emptyList(*L)) return;
    else {
        pp = L->pHead;
        L->pHead = pp->next;
        if (L->pHead != NULL) {
            L->pHead->prev = NULL;
        }
        free(pp);
        L->spt--;
        if (L->pHead == NULL) {
            L->pTail = NULL;
        }
    }
}

void del_After(DList *L, Node *q) {
    Node *pp;
    if (NULL == q || NULL == q->next) return;
    else {
        pp = q->next;
        q->next = pp->next;
        if (pp->next != NULL) {
            pp->next->prev = q;
        }
        if (pp == L->pTail) {
            L->pTail = q;
        }
        free(pp);
        L->spt--;
    }
}

void del_K(DList *L, char K[30]) {
    Node *pp = L->pHead, *q;
    while (pp != NULL && !strstr(pp->infor.hoten, K)) {
        pp = pp->next;
    }
    if (NULL == pp) {
        printf("Khong tim thay sinh vien co ten \"%s\" de xoa!\n", K);
        return;
    } else {
        if (pp == L->pHead) {
            del_Head(L);
        } else {
            q = pp->prev;
            del_After(L, q);
        }
        printf("Da xoa sinh vien thanh cong!\n");
    }
}
void processList(DList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    printf("\n--- Danh sach sinh vien (tu dau den cuoi, %d SV) ---\n", L.spt);
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->next;
    }
}

void processList_Nguoc(DList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pTail;
    printf("\n--- Danh sach sinh vien (tu cuoi ve dau, %d SV) ---\n", L.spt);
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->prev;
    }
}

void freeList(DList *L) {
    while (!emptyList(*L)) {
        del_Head(L);
    }
}

int main() {
    DList L;
    int kt = 0, chon, ma;
    char ten[30];
    Data x;
    Node *q;

    initList(&L);

    do {
        printf("\n===== CHUONG TRINH LAM VIEC VOI DSLK KEP SV =====\n");
        printf("1: Them nut vao dau danh sach\n");
        printf("2: Them nut vao cuoi danh sach\n");
        printf("3: Them nut vao sau mot nut (theo ma SV)\n");
        printf("4: Xoa nut o dau danh sach\n");
        printf("5: Xoa nut o sau mot nut (theo ma SV)\n");
        printf("6: Xoa sinh vien theo ten\n");
        printf("7: Tim kiem sinh vien theo ten\n");
        printf("8: Duyet danh sach nguoc (tu cuoi ve dau)\n");
        printf("9: Duyet danh sach xuoi (tu dau den cuoi)\n");
        printf("0: Thoat\n");
        printf("Moi ban chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap thong tin sv can them vao dau:\n");
                nhap(&x);
                if (x.masv > 0) insert_Head(&L, x);
                break;

            case 2:
                printf("Nhap thong tin sv can them vao cuoi:\n");
                nhap(&x);
                if (x.masv > 0) insert_Tail(&L, x);
                break;

            case 3:
                printf("Nhap ma SV cua nut q muon chen vao sau: ");
                scanf("%d", &ma);
                q = search_Ma(L, ma);
                if (q == NULL) {
                    printf("Khong tim thay SV co ma %d!\n", ma);
                } else {
                    printf("Nhap thong tin sv moi can chen:\n");
                    nhap(&x);
                    if (x.masv > 0) insert_After(&L, q, x);
                }
                break;

            case 4:
                if (emptyList(L)) printf("Danh sach dang rong!\n");
                else {
                    del_Head(&L);
                    printf("Da xoa nut dau danh sach!\n");
                }
                break;

            case 5:
                printf("Nhap ma SV cua nut q muon xoa phan tu dung sau no: ");
                scanf("%d", &ma);
                q = search_Ma(L, ma);
                if (q == NULL || q->next == NULL) {
                    printf("Khong tim thay nut q hoac sau q khong co phan tu nao!\n");
                } else {
                    del_After(&L, q);
                    printf("Da xoa nut sau SV co ma %d!\n", ma);
                }
                break;

            case 6:
                printf("Nhap ten sinh vien muon xoa: ");
                getchar();
                fgets(ten, sizeof(ten), stdin);
                if (strlen(ten) > 0 && ten[strlen(ten) - 1] == '\n') {
                    ten[strlen(ten) - 1] = '\0';
                }
                del_K(&L, ten);
                break;

            case 7:
                printf("Nhap ten sinh vien muon tim: ");
                getchar();
                fgets(ten, sizeof(ten), stdin);
                if (strlen(ten) > 0 && ten[strlen(ten) - 1] == '\n') {
                    ten[strlen(ten) - 1] = '\0';
                }
                q = search_Ten(L, ten);
                if (q == NULL) {
                    printf("Khong tim thay sinh vien co ten \"%s\"!\n", ten);
                } else {
                    printf("Tim thay sinh vien:\n");
                    in(q->infor);
                }
                break;

            case 8:
                processList_Nguoc(L);
                break;

            case 9:
                processList(L);
                break;

            case 0:
                freeList(&L);
                printf("Bye bye\n");
                kt = 1;
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);

    return 0;
}

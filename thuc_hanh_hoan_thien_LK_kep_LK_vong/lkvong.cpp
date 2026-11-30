#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoten[30];
    int masv;
    float diem1, diem2, diem3;
} SV;

typedef struct tagNode {
    SV infor;
    struct tagNode *prev;
    struct tagNode *next;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;

void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int EmptyList(LList L) {
    return L.pHead == NULL;
}

void Nhap(SV *sv) {
    printf("Ho ten: ");
    scanf(" %29[^\n]", sv->hoten);
    printf("Ma sinh vien: ");
    scanf("%d", &sv->masv);
    printf("Diem 1: ");
    scanf("%f", &sv->diem1);
    printf("Diem 2: ");
    scanf("%f", &sv->diem2);
    printf("Diem 3: ");
    scanf("%f", &sv->diem3);
}
void Xuat(SV sv) {
    printf("Ho ten: %s\tMa SV: %d"
           "\tDiem 1: %.2f\tDiem 2: %.2f"
           "\tDiem 3: %.2f\n",
           sv.hoten, sv.masv,
           sv.diem1, sv.diem2, sv.diem3);
}

void insertHead(LList *L, SV sv) {
    Node *pp = (Node*)malloc(sizeof(Node));

    if (pp == NULL) {
        printf("Khong du bo nho!\n");
        return;
    }
    pp->infor = sv;
    if (EmptyList(*L)) {
        pp->next = pp;
        pp->prev = pp;
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->next = L->pHead;
        pp->prev = L->pTail;
        L->pHead->prev = pp;
        L->pTail->next = pp;
        L->pHead = pp;
    }
    L->spt++;
}

void insertTail(LList *L, SV sv) {
    Node *pp = (Node*)malloc(sizeof(Node));

    if (pp == NULL) {
        printf("Khong du bo nho!\n");
        return;
    }
    pp->infor = sv;
    if (EmptyList(*L)) {
        pp->next = pp;
        pp->prev = pp;
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->next = L->pHead;
        pp->prev = L->pTail;
        L->pTail->next = pp;
        L->pHead->prev = pp;
        L->pTail = pp;
    }
    L->spt++;
}

void processListnext(LList L) {
    if (EmptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    do {
        Xuat(pp->infor);
        pp = pp->next;
    } while (pp != L.pHead);
}

void processListprev(LList L) {
    if (EmptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pTail;
    do {
        Xuat(pp->infor);
        pp = pp->prev;
    } while (pp != L.pTail);
}

void freeList(LList *L) {
    if (EmptyList(*L))
        return;

    Node *q = L->pHead;

    for (int i = 0; i < L->spt; i++) {
        Node *temp = q;
        q = q->next;
        free(temp);
    }

    initList(L);
}

void splitList(LList *L, LList *L1, LList *L2) {
    freeList(L1);
    freeList(L2);

    if (EmptyList(*L)) {
        printf("Danh sach rong!\n");
        return;
    }

    Node *q = L->pHead;
    int n = L->spt;

    for (int i = 0; i < n; i++) {
        if (q->infor.masv % 2 == 0)
            insertTail(L1, q->infor);
        else
            insertTail(L2, q->infor);

        q = q->next;
    }
    printf("Da tach danh sach thanh cong!\n");
    printf("\nDanh sach ma chan:\n");
    processListnext(*L1);
    printf("\nDanh sach ma le:\n");
    processListnext(*L2);
}

void mergeList(LList *L, LList *L1, LList *L2) {
    if (L == L1 || L == L2 ||
        L1 == L2) {
        printf("Cac danh sach phai khac nhau!\n");
        return;
    }
    freeList(L);
    if (!EmptyList(*L1)) {
        Node *q = L1->pHead;
        int n = L1->spt;
        for (int i = 0; i < n; i++) {
            insertTail(L, q->infor);
            q = q->next;
        }
    }
    if (!EmptyList(*L2)) {
        Node *q = L2->pHead;
        int n = L2->spt;
        for (int i = 0; i < n; i++) {
            insertTail(L, q->infor);
            q = q->next;
        }
    }
    printf("Da ghep hai danh sach thanh cong!\n");
}

int main() {
    LList L, L1, L2;
    SV x;
    int chon, ma;
    char ten[30];
    initList(&L);
    initList(&L1);
    initList(&L2);
    do {
        printf("\n===== QUAN LY SINH VIEN =====\n");
        printf("1. Them vao dau danh sach\n");
        printf("2. Them vao cuoi danh sach\n");
        printf("3. Tach danh sach\n");
        printf("4. Ghep danh sach\n");
        printf("5. Duyet danh sach next\n");
        printf("6. Duyet danh sach prev\n");
        printf("0. Thoat\n");

        printf("Moi ban chon: ");

        if (scanf("%d", &chon) != 1) {
            printf("Du lieu khong hop le!\n");
            break;
        }

        switch (chon) {
            case 1:
                Nhap(&x);
                if (x.masv > 0)
                    insertHead(&L, x);
                else
                    printf("Ma sinh vien phai lon hon 0!\n");
                break;

            case 2:
                Nhap(&x);
                if (x.masv > 0)
                    insertTail(&L, x);
                else
                    printf("Ma sinh vien phai lon hon 0!\n");
                break;
            case 3:
                splitList(&L, &L1, &L2);
                break;

            case 4:
                mergeList(&L, &L1, &L2);
                processListnext(L);
                break;

            case 5:
                processListnext(L);
                break;

            case 6:
                processListprev(L);
                break;

            case 0:
                printf("Bye bye!\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (chon != 0);

    freeList(&L);
    freeList(&L1);
    freeList(&L2);

    return 0;
}


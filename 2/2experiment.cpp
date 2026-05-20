#include <cstdio>
#include <cstdlib>
#include <cstring>

#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0
#define INFEASIBLE -1
#define OVERFLOW -2

#ifdef _WIN32
   #define CLEAR "cls"
#else
   #define CLEAR "clear"
#endif

typedef int status;
typedef int ElemType;

#define NAME_LEN 64
#define FILE_NAME_LEN 128
#define MAX_LIST_NUM 10

/* ---------- 单链表结点定义 ---------- */
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

/* ---------- 命名线性表（多表管理） ---------- */
typedef struct {
    char name[NAME_LEN];
    LinkList L;       // L==NULL 表示该表不存在
} NamedList;

typedef struct {
    NamedList elem[MAX_LIST_NUM];
    int length;
} LISTS;

/* ---------- 全局管理器 ---------- */
static LISTS gLists;
static int gCurrent = -1;   // 当前链表在 gLists.elem 中的下标

/* ---------- 工具函数声明 ---------- */
void InitManager(LISTS &Lists);
void Pause(void);
const char *StatusText(status s);
LinkList *CurrentList(void);
void PrintCurrentInfo(void);
void ShowAllLists(void);
void PrintMenu(void);

/* ---------- 链表基本操作 ---------- */
status InitList(LinkList &L);
status DestroyList(LinkList &L);
status ClearList(LinkList &L);
status ListEmpty(LinkList L);
int  ListLength(LinkList L);
status GetElem(LinkList L, int i, ElemType &e);
int  LocateElem(LinkList L, ElemType e);
status PriorElem(LinkList L, ElemType e, ElemType &pre);
status NextElem(LinkList L, ElemType e, ElemType &next);
status ListInsert(LinkList &L, int i, ElemType e);
status ListDelete(LinkList &L, int i, ElemType &e);
status ListTraverse(LinkList L);

/* ---------- 文件与多表管理 ---------- */
status SaveList(LinkList L, const char FileName[]);
status LoadList(LinkList &L, const char FileName[]);
int  LocateList(LISTS Lists, char ListName[]);
status AddList(LISTS &Lists, char ListName[]);
status RemoveList(LISTS &Lists, char ListName[]);

/* ---------- 附加功能 ---------- */
status reverseList(LinkList &L);
status RemoveNthFromEnd(LinkList &L, int n);
status sortList(LinkList &L);

/* ---------- 菜单动作 ---------- */
void OpInitList(void);
void OpDestroyList(void);
void OpClearList(void);
void OpListEmpty(void);
void OpListLength(void);
void OpGetElem(void);
void OpLocateElem(void);
void OpPriorElem(void);
void OpNextElem(void);
void OpListInsert(void);
void OpListDelete(void);
void OpListTraverse(void);
void OpSaveList(void);
void OpLoadList(void);
void OpAddList(void);
void OpRemoveList(void);
void OpLocateList(void);
void OpSwitchList(void);
void OpShowLists(void);
void OpReverseList(void);
void OpRemoveNthFromEnd(void);
void OpSortList(void);

typedef void (*MenuFunc)(void);

typedef struct {
    int code;
    const char *text;
    MenuFunc func;
} MenuItem;

static MenuItem menu[] = {
    { 1,  "InitList：初始化当前链表",        OpInitList },
    { 2,  "DestroyList：销毁当前链表",       OpDestroyList },
    { 3,  "ClearList：清空当前链表",         OpClearList },
    { 4,  "ListEmpty：判断当前链表是否为空",  OpListEmpty },
    { 5,  "ListLength：求当前链表长度",      OpListLength },
    { 6,  "GetElem：获取第 i 个元素",        OpGetElem },
    { 7,  "LocateElem：查找元素位置",        OpLocateElem },
    { 8,  "PriorElem：获取前驱元素",         OpPriorElem },
    { 9,  "NextElem：获取后继元素",          OpNextElem },
    { 10, "ListInsert：插入元素",            OpListInsert },
    { 11, "ListDelete：删除元素",            OpListDelete },
    { 12, "ListTraverse：遍历当前链表",      OpListTraverse },
    { 13, "SaveList：保存当前链表到文件",    OpSaveList },
    { 14, "LoadList：从文件加载链表",        OpLoadList },
    { 15, "AddList：增加一个新链表",         OpAddList },
    { 16, "RemoveList：移除一个链表",        OpRemoveList },
    { 17, "LocateList：按名称查找链表",      OpLocateList },
    { 18, "SwitchList：切换当前链表",        OpSwitchList },
    { 19, "ShowLists：显示所有链表",         OpShowLists },
    { 20, "reverseList：链表翻转",           OpReverseList },
    { 21, "RemoveNthFromEnd：删倒数第N个",   OpRemoveNthFromEnd },
    { 22, "sortList：链表排序",              OpSortList },
    { 0,  "Exit：退出系统",                  NULL }
};

/* ================= 主程序：表驱动菜单 ================= */
int main(void)
{
    system("chcp 65001 > nul");   // 设置控制台为 UTF-8，解决中文乱码
    InitManager(gLists);

    int op;
    while (1) {
        system(CLEAR);
        PrintCurrentInfo();
        PrintMenu();
        printf("请选择操作编号：");

        if (scanf("%d", &op) != 1) {
            while (getchar() != '\n') {}
            printf("输入不是整数，请重新输入。\n");
            Pause();
            continue;
        }

        if (op == 0) {
            printf("系统已退出。\n");
            break;
        }

        int found = 0;
        for (int i = 0; menu[i].text != NULL; ++i) {
            if (menu[i].code == op) {
                found = 1;
                if (menu[i].func != NULL) {
                    menu[i].func();
                }
                break;
            }
        }
        if (!found) {
            printf("没有这个菜单编号。\n");
        }
        Pause();
    }

    /* 退出前释放所有已存在的链表 */
    for (int i = 0; i < gLists.length; ++i) {
        if (gLists.elem[i].L != NULL) {
            DestroyList(gLists.elem[i].L);
        }
    }
    return 0;
}

/* ================= 工具函数 ================= */
void InitManager(LISTS &Lists)
{
    for (int i = 0; i < MAX_LIST_NUM; ++i) {
        Lists.elem[i].name[0] = '\0';
        Lists.elem[i].L = NULL;
    }

    /* 预置一个未初始化的 default 表槽位 */
    Lists.length = 1;
    strcpy(Lists.elem[0].name, "default");
    gCurrent = 0;
}

void Pause(void)
{
    printf("\n按回车继续...");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    getchar();
}

const char *StatusText(status s)
{
    if (s == OK)         return "OK";
    if (s == ERROR)      return "ERROR";
    if (s == INFEASIBLE) return "INFEASIBLE";
    if (s == OVERFLOW)   return "OVERFLOW";
    if (s == TRUE)       return "TRUE";
    if (s == FALSE)      return "FALSE";
    return "UNKNOWN";
}

LinkList *CurrentList(void)
{
    if (gCurrent < 0 || gCurrent >= gLists.length) {
        printf("当前没有选中的链表。请先执行 AddList，再执行 SwitchList 或直接操作新链表。\n");
        return NULL;
    }
    return &gLists.elem[gCurrent].L;
}

void PrintCurrentInfo(void)
{
    printf("\n[多表状态] 已管理表数：%d/%d", gLists.length, MAX_LIST_NUM);
    if (gCurrent >= 0 && gCurrent < gLists.length) {
        LinkList L = gLists.elem[gCurrent].L;
        printf("；当前表：%s；", gLists.elem[gCurrent].name);
        if (L == NULL) {
            printf("状态：不存在\n");
        } else {
            printf("长度：%d\n", ListLength(L));
        }
    } else {
        printf("；当前表：未选择\n");
    }
}

void ShowAllLists(void)
{
    if (gLists.length == 0) {
        printf("当前没有任何链表。\n");
        return;
    }
    printf("\n序号\t名称\t\t状态\t\t长度\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < gLists.length; ++i) {
        LinkList L = gLists.elem[i].L;
        printf("%d\t%-12s\t", i + 1, gLists.elem[i].name);
        if (L == NULL) {
            printf("不存在\t\t0");
        } else {
            printf("存在\t\t%d", ListLength(L));
        }
        if (i == gCurrent) printf("  <-- 当前");
        printf("\n");
    }
}

void PrintMenu(void)
{
    static const char *names[] = {
        "InitList初始化链表",     "DestroyList销毁链表",    "ClearList清空链表",
        "ListEmpty判断空链表",    "ListLength求链表长度",   "GetElem获取第i个元素",
        "LocateElem查找元素位置", "PriorElem获取前驱元素",  "NextElem获取后继元素",
        "ListInsert插入元素",     "ListDelete删除元素",     "ListTraverse遍历链表",
        "SaveList保存到文件",     "LoadList从文件加载",     "AddList增加新链表",
        "RemoveList移除链表",     "LocateList查找链表",     "SwitchList切换当前链表",
        "ShowLists显示所有链表",  "reverseList链表翻转",    "RemoveNthFromEnd删倒数第N",
        "sortList链表排序"
    };

    printf("\n");
    printf("======================================================================\n");
    printf("||                    单链表集成演示系统  Menu                     ||\n");
    printf("======================================================================\n");

    for (int i = 0; i < 11; ++i) {
        printf("||  %2d. %-24s ||  %2d. %-24s ||\n",
               i + 1, names[i], i + 12, names[i + 11]);
    }

    printf("||  %2d. %-24s ||  %-28s ||\n", 0, "Exit", " ");
    printf("======================================================================\n");
    printf("提示：启动后先执行 InitList 初始化当前链表，或 AddList 创建新链表。\n");
}

/* ================= 链表基本操作 ================= */

status InitList(LinkList &L)
{
    if (L != NULL) {
        return INFEASIBLE;
    }
    L = (LinkList)malloc(sizeof(LNode));
    if (L == NULL) {
        return OVERFLOW;
    }
    L->next = NULL;
    return OK;
}

status DestroyList(LinkList &L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    LinkList p;
    while (L != NULL) {
        p = L;
        L = L->next;
        free(p);
    }
    L = NULL;
    return OK;
}

status ClearList(LinkList &L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    LinkList p = L->next;
    while (p != NULL) {
        LinkList q = p->next;
        free(p);
        p = q;
    }
    L->next = NULL;
    return OK;
}

status ListEmpty(LinkList L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    return (L->next == NULL) ? TRUE : FALSE;
}

int ListLength(LinkList L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    int len = 0;
    LinkList p = L->next;
    while (p != NULL) {
        len++;
        p = p->next;
    }
    return len;
}

status GetElem(LinkList L, int i, ElemType &e)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    if (i < 1) {
        return ERROR;
    }
    LinkList p = L->next;
    int k = 1;
    while (p != NULL && k < i) {
        p = p->next;
        k++;
    }
    if (p == NULL) {
        return ERROR;
    }
    e = p->data;
    return OK;
}

int LocateElem(LinkList L, ElemType e)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    LinkList p = L->next;
    int pos = 1;
    while (p != NULL) {
        if (p->data == e) {
            return pos;
        }
        p = p->next;
        pos++;
    }
    return 0;
}

status PriorElem(LinkList L, ElemType e, ElemType &pre)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    if (L->next == NULL) {
        return ERROR;
    }
    LinkList p = L;          // p 指向 e 的前驱结点
    LinkList q = L->next;    // q 指向当前考察结点
    while (q != NULL) {
        if (q->data == e) {
            if (p == L) {    // 第一个数据结点，无前驱
                return ERROR;
            }
            pre = p->data;
            return OK;
        }
        p = q;
        q = q->next;
    }
    return ERROR;
}

status NextElem(LinkList L, ElemType e, ElemType &next)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    LinkList p = L->next;
    while (p != NULL && p->next != NULL) {
        if (p->data == e) {
            next = p->next->data;
            return OK;
        }
        p = p->next;
    }
    return ERROR;
}

status ListInsert(LinkList &L, int i, ElemType e)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    if (i < 1) {
        return ERROR;
    }
    LinkList p = L;
    int k = 0;
    while (p != NULL && k < i - 1) {
        p = p->next;
        k++;
    }
    if (p == NULL) {
        return ERROR;
    }
    LinkList newNode = (LinkList)malloc(sizeof(LNode));
    if (newNode == NULL) {
        return OVERFLOW;
    }
    newNode->data = e;
    newNode->next = p->next;
    p->next = newNode;
    return OK;
}

status ListDelete(LinkList &L, int i, ElemType &e)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    if (i < 1) {
        return ERROR;
    }
    LinkList p = L;
    int k = 0;
    while (p->next != NULL && k < i - 1) {
        p = p->next;
        k++;
    }
    if (p->next == NULL) {
        return ERROR;
    }
    LinkList q = p->next;
    e = q->data;
    p->next = q->next;
    free(q);
    return OK;
}

status ListTraverse(LinkList L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    printf("当前链表元素：");
    LinkList p = L->next;
    if (p == NULL) {
        printf("<空表>");
    } else {
        while (p != NULL) {
            printf("%d", p->data);
            p = p->next;
            if (p != NULL) printf(" ");
        }
    }
    printf("\n");
    return OK;
}

/* ================= 文件与多表管理 ================= */

status SaveList(LinkList L, const char FileName[])
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    FILE *fp = fopen(FileName, "w");
    if (fp == NULL) {
        return ERROR;
    }
    int len = ListLength(L);
    fprintf(fp, "%d\n", len);
    LinkList p = L->next;
    while (p != NULL) {
        fprintf(fp, "%d", p->data);
        p = p->next;
        if (p != NULL) fprintf(fp, " ");
    }
    fprintf(fp, "\n");
    fclose(fp);
    return OK;
}

status LoadList(LinkList &L, const char FileName[])
{
    if (L != NULL) {
        return INFEASIBLE;
    }

    FILE *fp = fopen(FileName, "r");
    if (fp == NULL) {
        return ERROR;
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1 || n < 0) {
        fclose(fp);
        return ERROR;
    }

    /* 创建头结点 */
    L = (LinkList)malloc(sizeof(LNode));
    if (L == NULL) {
        fclose(fp);
        return OVERFLOW;
    }
    L->next = NULL;

    LinkList tail = L;
    for (int i = 0; i < n; ++i) {
        int val;
        if (fscanf(fp, "%d", &val) != 1) {
            DestroyList(L);
            fclose(fp);
            return ERROR;
        }
        LinkList newNode = (LinkList)malloc(sizeof(LNode));
        if (newNode == NULL) {
            DestroyList(L);
            fclose(fp);
            return OVERFLOW;
        }
        newNode->data = val;
        newNode->next = NULL;
        tail->next = newNode;
        tail = newNode;
    }

    fclose(fp);
    return OK;
}

int LocateList(LISTS Lists, char ListName[])
{
    for (int i = 0; i < Lists.length; ++i) {
        if (strcmp(Lists.elem[i].name, ListName) == 0) {
            return i + 1;
        }
    }
    return 0;
}

status AddList(LISTS &Lists, char ListName[])
{
    if (Lists.length >= MAX_LIST_NUM) {
        return ERROR;
    }
    if (LocateList(Lists, ListName) != 0) {
        return ERROR;
    }

    int pos = Lists.length;
    strncpy(Lists.elem[pos].name, ListName, NAME_LEN - 1);
    Lists.elem[pos].name[NAME_LEN - 1] = '\0';
    Lists.elem[pos].L = NULL;

    status ret = InitList(Lists.elem[pos].L);
    if (ret != OK) {
        Lists.elem[pos].name[0] = '\0';
        return ret;
    }

    Lists.length++;
    return OK;
}

status RemoveList(LISTS &Lists, char ListName[])
{
    int pos = LocateList(Lists, ListName) - 1;
    if (pos < 0) {
        return ERROR;
    }

    if (Lists.elem[pos].L != NULL) {
        DestroyList(Lists.elem[pos].L);
    }

    for (int i = pos; i < Lists.length - 1; ++i) {
        Lists.elem[i] = Lists.elem[i + 1];
    }

    Lists.length--;
    Lists.elem[Lists.length].name[0] = '\0';
    Lists.elem[Lists.length].L = NULL;

    if (Lists.length == 0) {
        gCurrent = -1;
    } else if (gCurrent == pos) {
        gCurrent = (pos < Lists.length) ? pos : Lists.length - 1;
    } else if (gCurrent > pos) {
        gCurrent--;
    }
    return OK;
}

/* ================= 附加功能 ================= */

status reverseList(LinkList &L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    LinkList prev = NULL;
    LinkList curr = L->next;
    while (curr != NULL) {
        LinkList next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    L->next = prev;
    return OK;
}

status RemoveNthFromEnd(LinkList &L, int n)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    if (n <= 0) {
        return ERROR;
    }

    LinkList fast = L;
    for (int i = 0; i < n; ++i) {
        if (fast == NULL) break;
        fast = fast->next;
    }
    if (fast == NULL) {
        return ERROR;   // n 超过链表长度
    }

    LinkList slow = L;
    while (fast->next != NULL) {
        slow = slow->next;
        fast = fast->next;
    }

    /* slow->next 即为待删除的倒数第 n 个结点 */
    LinkList del = slow->next;
    slow->next = del->next;
    free(del);
    return OK;
}

status sortList(LinkList &L)
{
    if (L == NULL) {
        return INFEASIBLE;
    }
    if (L->next == NULL || L->next->next == NULL) {
        return OK;   // 空表或只有一个元素
    }

    LinkList end = NULL;
    while (end != L->next) {
        LinkList p = L->next;
        while (p->next != end) {
            if (p->data > p->next->data) {
                ElemType tmp = p->data;
                p->data = p->next->data;
                p->next->data = tmp;
            }
            p = p->next;
        }
        end = p;
    }
    return OK;
}

/* ================= 菜单动作实现 ================= */

void OpInitList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = InitList(*L);
    printf("InitList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpDestroyList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = DestroyList(*L);
    printf("DestroyList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpClearList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = ClearList(*L);
    printf("ClearList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpListEmpty(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = ListEmpty(*L);
    if (ret == TRUE) {
        printf("当前链表为空。返回：TRUE(%d)\n", ret);
    } else if (ret == FALSE) {
        printf("当前链表非空。返回：FALSE(%d)\n", ret);
    } else {
        printf("ListEmpty 返回：INFEASIBLE(%d)\n", ret);
    }
}

void OpListLength(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    int len = ListLength(*L);
    if (len == INFEASIBLE) {
        printf("ListLength 返回：INFEASIBLE(%d)\n", len);
    } else {
        printf("当前链表长度为：%d\n", len);
    }
}

void OpGetElem(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    int i;
    ElemType e;
    printf("请输入元素位序 i：");
    scanf("%d", &i);
    status ret = GetElem(*L, i, e);
    if (ret == OK) {
        printf("第 %d 个元素为：%d\n", i, e);
    } else {
        printf("GetElem 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpLocateElem(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    ElemType e;
    printf("请输入要查找的元素 e：");
    scanf("%d", &e);
    int pos = LocateElem(*L, e);
    if (pos == INFEASIBLE) {
        printf("LocateElem 返回：INFEASIBLE(%d)\n", pos);
    } else if (pos == 0) {
        printf("元素 %d 不存在，返回 0。\n", e);
    } else {
        printf("元素 %d 的位序为：%d\n", e, pos);
    }
}

void OpPriorElem(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    ElemType e, pre;
    printf("请输入元素 e：");
    scanf("%d", &e);
    status ret = PriorElem(*L, e, pre);
    if (ret == OK) {
        printf("元素 %d 的前驱为：%d\n", e, pre);
    } else {
        printf("PriorElem 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpNextElem(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    ElemType e, next;
    printf("请输入元素 e：");
    scanf("%d", &e);
    status ret = NextElem(*L, e, next);
    if (ret == OK) {
        printf("元素 %d 的后继为：%d\n", e, next);
    } else {
        printf("NextElem 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpListInsert(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    int i;
    ElemType e;
    printf("请输入插入位置 i 和元素 e（例如：1 99）：");
    scanf("%d%d", &i, &e);
    status ret = ListInsert(*L, i, e);
    printf("ListInsert 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) ListTraverse(*L);
}

void OpListDelete(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    int i;
    ElemType e;
    printf("请输入删除位置 i：");
    scanf("%d", &i);
    status ret = ListDelete(*L, i, e);
    if (ret == OK) {
        printf("删除成功，被删元素为：%d\n", e);
        ListTraverse(*L);
    } else {
        printf("ListDelete 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpListTraverse(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = ListTraverse(*L);
    if (ret != OK) {
        printf("ListTraverse 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpSaveList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    if (*L == NULL) {
        printf("当前链表未初始化，无法保存。请先执行 InitList 并插入数据。\n");
        return;
    }
    char filename[FILE_NAME_LEN];
    printf("请输入保存文件名：");
    scanf("%127s", filename);
    status ret = SaveList(*L, filename);
    printf("SaveList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpLoadList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    char filename[FILE_NAME_LEN];
    printf("请输入加载文件名：");
    scanf("%127s", filename);

    /* 如果当前链表已存在，先销毁再加载，避免 INFEASIBLE */
    if (*L != NULL) {
        printf("当前链表已存在，自动销毁后加载...\n");
        DestroyList(*L);
    }

    status ret = LoadList(*L, filename);
    printf("LoadList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) {
        printf("文件 %s 加载成功，当前链表长度：%d\n", filename, ListLength(*L));
        ListTraverse(*L);
    }
}

void OpAddList(void)
{
    char name[NAME_LEN];
    printf("请输入新链表名称：");
    scanf("%63s", name);
    status ret = AddList(gLists, name);
    printf("AddList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) {
        gCurrent = gLists.length - 1;
        printf("已自动切换到新链表：%s\n", gLists.elem[gCurrent].name);
    }
}

void OpRemoveList(void)
{
    char name[NAME_LEN];
    printf("请输入要移除的链表名称：");
    scanf("%63s", name);
    status ret = RemoveList(gLists, name);
    printf("RemoveList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpLocateList(void)
{
    char name[NAME_LEN];
    printf("请输入要查找的链表名称：");
    scanf("%63s", name);
    int pos = LocateList(gLists, name);
    if (pos == 0) {
        printf("名称为 %s 的链表不存在，返回 0。\n", name);
    } else {
        printf("名称为 %s 的链表逻辑序号为：%d\n", name, pos);
    }
}

void OpSwitchList(void)
{
    char name[NAME_LEN];
    printf("请输入要切换到的链表名称：");
    scanf("%63s", name);
    int pos = LocateList(gLists, name);
    if (pos == 0) {
        printf("名称为 %s 的链表不存在。\n", name);
    } else {
        gCurrent = pos - 1;
        printf("已切换到：%s\n", gLists.elem[gCurrent].name);
    }
}

void OpShowLists(void)
{
    ShowAllLists();
}

void OpReverseList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = reverseList(*L);
    printf("reverseList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) ListTraverse(*L);
}

void OpRemoveNthFromEnd(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    int n;
    printf("请输入 n（删除倒数第 n 个结点）：");
    scanf("%d", &n);
    status ret = RemoveNthFromEnd(*L, n);
    printf("RemoveNthFromEnd 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) ListTraverse(*L);
}

void OpSortList(void)
{
    LinkList *L = CurrentList();
    if (L == NULL) return;
    status ret = sortList(*L);
    printf("sortList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) ListTraverse(*L);
}

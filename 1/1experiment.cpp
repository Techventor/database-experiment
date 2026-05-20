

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

#define LIST_INIT_SIZE 100
#define LISTINCREMENT 10
#define MAX_LIST_NUM 10
#define NAME_LEN 64
#define FILE_NAME_LEN 128

typedef struct {
    ElemType *elem;
    int length;
    int listsize;
} SqList;

typedef struct {
    char name[NAME_LEN];
    SqList L;
} NamedList;

typedef struct {
    NamedList elem[MAX_LIST_NUM];
    int length;
} LISTS;

/* 全局管理器：用来做菜单演示 */
static LISTS gLists;
static int gCurrent = -1;   // 当前线性表在 gLists.elem 中的下标，-1 表示未选择

/* ---------- 工具函数声明 ---------- */
void InitManager(LISTS &Lists);
void Pause(void);
const char *StatusText(status s);
SqList *CurrentList(void);
void PrintCurrentInfo(void);
void ShowAllLists(void);
void PrintMenu(void);

/* ---------- 线性表基本操作 ---------- */
status InitList(SqList &L);
status DestroyList(SqList &L);
status ClearList(SqList &L);
status ListEmpty(SqList L);
status ListLength(SqList L);
status GetElem(SqList L, int i, ElemType &e);
int LocateElem(SqList L, ElemType e);
status PriorElem(SqList L, ElemType e, ElemType &pre);
status NextElem(SqList L, ElemType e, ElemType &next);
status ListInsert(SqList &L, int i, ElemType e);
status ListDelete(SqList &L, int i, ElemType &e);
status ListTraverse(SqList L);

/* ---------- 文件与多表管理 ---------- */
status SaveList(SqList L, const char FileName[]);
status LoadList(SqList &L, const char FileName[]);
int LocateList(LISTS Lists, char ListName[]);
status AddList(LISTS &Lists, char ListName[]);
status RemoveList(LISTS &Lists, char ListName[]);

/* ---------- 附加功能 ---------- */
status SortList(SqList &L);
status MaxSubArray(SqList L, ElemType &ans);
status SubArrayNum(SqList L, ElemType k, int &cnt);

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
void OpSortList(void);
void OpMaxSubArray(void);
void OpSubArrayNum(void);

typedef void (*MenuFunc)(void);

typedef struct {
    int code;
    const char *text;
    MenuFunc func;
} MenuItem;

static MenuItem menu[] = {
    { 1,  "InitList：初始化当前线性表", OpInitList },
    { 2,  "DestroyList：销毁当前线性表", OpDestroyList },
    { 3,  "ClearList：清空当前线性表", OpClearList },
    { 4,  "ListEmpty：判定当前表是否为空", OpListEmpty },
    { 5,  "ListLength：求当前表长度", OpListLength },
    { 6,  "GetElem：获取第 i 个元素", OpGetElem },
    { 7,  "LocateElem：查找元素位置", OpLocateElem },
    { 8,  "PriorElem：获取前驱元素", OpPriorElem },
    { 9,  "NextElem：获取后继元素", OpNextElem },
    { 10, "ListInsert：插入元素", OpListInsert },
    { 11, "ListDelete：删除元素", OpListDelete },
    { 12, "ListTraverse：遍历当前表", OpListTraverse },
    { 13, "SaveList：保存当前表到文件", OpSaveList },
    { 14, "LoadList：从文件加载到当前表", OpLoadList },
    { 15, "AddList：增加一个新线性表", OpAddList },
    { 16, "RemoveList：移除一个线性表", OpRemoveList },
    { 17, "LocateList：按名称查找线性表", OpLocateList },
    { 18, "SwitchList：切换当前线性表", OpSwitchList },
    { 19, "ShowLists：显示所有线性表", OpShowLists },
    { 20, "SortList：当前表升序排序", OpSortList },
    { 21, "MaxSubArray：最大连续子数组和", OpMaxSubArray },
    { 22, "SubArrayNum：和为 K 的连续子数组个数", OpSubArrayNum },
    { 0,  "Exit：退出系统", NULL }
};

/* ================= 主程序：表驱动菜单 ================= */
int main(void)
{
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

    /* 程序退出前释放所有已存在的线性表 */
    for (int i = 0; i < gLists.length; ++i) {
        if (gLists.elem[i].L.elem != NULL) {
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
        Lists.elem[i].L.elem = NULL;
        Lists.elem[i].L.length = 0;
        Lists.elem[i].L.listsize = 0;
    }

    /*
     * 预置一个未初始化的 default 表槽位。
     * 这样程序启动后可以直接选择 1.InitList，避免必须先 AddList。
     */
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
    if (s == OK) return "OK";
    if (s == ERROR) return "ERROR";
    if (s == INFEASIBLE) return "INFEASIBLE";
    if (s == OVERFLOW) return "OVERFLOW";
    if (s == TRUE) return "TRUE";      
    if (s == FALSE) return "FALSE";     
    return "UNKNOWN";
}

SqList *CurrentList(void)
{
    if (gCurrent < 0 || gCurrent >= gLists.length) {
        printf("当前没有选中的线性表。请先执行 AddList，再执行 SwitchList 或直接操作新表。\n");
        return NULL;
    }
    return &gLists.elem[gCurrent].L;
}

void PrintCurrentInfo(void)
{
    printf("\n[多表状态] 已管理表数：%d/%d", gLists.length, MAX_LIST_NUM);
    if (gCurrent >= 0 && gCurrent < gLists.length) {
        SqList &L = gLists.elem[gCurrent].L;
        printf("；当前表：%s；", gLists.elem[gCurrent].name);
        if (L.elem == NULL) {
            printf("状态：不存在\n");
        } else {
            printf("长度：%d；容量：%d\n", L.length, L.listsize);
        }
    } else {
        printf("；当前表：未选择\n");
    }
}

void ShowAllLists(void)
{
    if (gLists.length == 0) {
        printf("当前没有任何线性表。\n");
        return;
    }
    printf("\n序号\t名称\t\t状态\t\t长度/容量\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < gLists.length; ++i) {
        SqList &L = gLists.elem[i].L;
        printf("%d\t%-12s\t", i + 1, gLists.elem[i].name);
        if (L.elem == NULL) {
            printf("不存在\t\t0/0");
        } else {
            printf("存在\t\t%d/%d", L.length, L.listsize);
        }
        if (i == gCurrent) printf("  <-- 当前");
        printf("\n");
    }
}

void PrintMenu(void)
{
    static const char *names[] = {
        "InitList初始化当前线性表", "DestroyList销毁线性表", "ClearList清空当前线性表", "ListEmpty判断空线性表", "ListLength求当前表长度", "GetElem获取第 i 个元素",
        "LocateElem查找元素位置", "PriorElem获取前驱元素", "NextElem获取后继元素", "ListInsert插入元素", "ListDelete删除元素", "ListTraverse遍历当前表",
        "SaveList保存当前表到文件", "LoadList从文件加载到表", "AddList增加新线性表", "RemoveList移除线性表", "LocateList查找线性表", "SwitchList切换当前线性表",
        "ShowLists显示所有线性表", "SortList当前表升序排序", "MaxSubArray最大子数组和", "SubArrayNum子数组个数"
    };

    printf("\n");
    printf("======================================================================\n");
    printf("||                    顺序表集成演示系统  Menu                     ||\n");
    printf("======================================================================\n");

    for (int i = 0; i < 11; ++i) {
        printf("||  %2d. %-24s ||  %2d. %-24s ||\n",
               i + 1, names[i], i + 12, names[i + 11]);
    }

    printf("||  %2d. %-24s ||  %-28s ||\n", 0, "Exit", " ");
    printf("======================================================================\n");
    printf("提示：启动后直接使用addlist会自动创建新表。\n");
}

/* ================= 线性表基本操作 ================= */
status InitList(SqList &L)
{
    if (L.elem != NULL) {
        return INFEASIBLE;
    }
    L.elem = (ElemType *)malloc(sizeof(ElemType) * LIST_INIT_SIZE);
    if (L.elem == NULL) {
        return OVERFLOW;
    }
    L.length = 0;
    L.listsize = LIST_INIT_SIZE;
    return OK;
}

status DestroyList(SqList &L)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    free(L.elem);
    L.elem = NULL;
    L.length = 0;
    L.listsize = 0;
    return OK;
}

status ClearList(SqList &L)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    L.length = 0;
    return OK;
}

status ListEmpty(SqList L)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    return (L.length == 0) ? TRUE : FALSE;
}

status ListLength(SqList L)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    return L.length;
}

status GetElem(SqList L, int i, ElemType &e)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    if (i < 1 || i > L.length) {
        return ERROR;
    }
    e = L.elem[i - 1];
    return OK;
}

int LocateElem(SqList L, ElemType e)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    for (int i = 0; i < L.length; ++i) {
        if (L.elem[i] == e) {
            return i + 1;
        }
    }
    return 0;
}

status PriorElem(SqList L, ElemType e, ElemType &pre)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    for (int i = 1; i < L.length; ++i) {
        if (L.elem[i] == e) {
            pre = L.elem[i - 1];
            return OK;
        }
    }
    return ERROR;
}

status NextElem(SqList L, ElemType e, ElemType &next)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    for (int i = 0; i < L.length - 1; ++i) {
        if (L.elem[i] == e) {
            next = L.elem[i + 1];
            return OK;
        }
    }
    return ERROR;
}

status ListInsert(SqList &L, int i, ElemType e)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    if (i < 1 || i > L.length + 1) {
        return ERROR;
    }
    if (L.length >= L.listsize) {
        int newSize = L.listsize + LISTINCREMENT;
        ElemType *newBase = (ElemType *)realloc(L.elem, sizeof(ElemType) * newSize);
        if (newBase == NULL) {
            return OVERFLOW;
        }
        L.elem = newBase;
        L.listsize = newSize;
    }
    for (int j = L.length - 1; j >= i - 1; --j) {
        L.elem[j + 1] = L.elem[j];
    }
    L.elem[i - 1] = e;
    L.length++;
    return OK;
}

status ListDelete(SqList &L, int i, ElemType &e)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    if (i < 1 || i > L.length) {
        return ERROR;
    }
    e = L.elem[i - 1];
    for (int j = i; j < L.length; ++j) {
        L.elem[j - 1] = L.elem[j];
    }
    L.length--;
    return OK;
}

status ListTraverse(SqList L)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    printf("当前表元素：");
    if (L.length == 0) {
        printf("<空表>");
    } else {
        for (int i = 0; i < L.length; ++i) {
            if (i != 0) printf(" ");
            printf("%d", L.elem[i]);
        }
    }
    printf("\n");
    return OK;
}

/* ================= 文件与多表管理 ================= */
status SaveList(SqList L, const char FileName[])
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    FILE *fp = fopen(FileName, "w");
    if (fp == NULL) {
        return ERROR;
    }
    fprintf(fp, "%d\n", L.length);
    for (int i = 0; i < L.length; ++i) {
        fprintf(fp, "%d", L.elem[i]);
        if (i != L.length - 1) fprintf(fp, " ");
    }
    fprintf(fp, "\n");
    fclose(fp);
    return OK;
}

status LoadList(SqList &L, const char FileName[])
{
    if (L.elem != NULL) {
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

    int capacity = (n > LIST_INIT_SIZE) ? n : LIST_INIT_SIZE;
    L.elem = (ElemType *)malloc(sizeof(ElemType) * capacity);
    if (L.elem == NULL) {
        fclose(fp);
        return OVERFLOW;
    }

    for (int i = 0; i < n; ++i) {
        if (fscanf(fp, "%d", &L.elem[i]) != 1) {
            free(L.elem);
            L.elem = NULL;
            L.length = 0;
            L.listsize = 0;
            fclose(fp);
            return ERROR;
        }
    }

    L.length = n;
    L.listsize = capacity;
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
    Lists.elem[pos].L.elem = NULL;
    Lists.elem[pos].L.length = 0;
    Lists.elem[pos].L.listsize = 0;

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

    if (Lists.elem[pos].L.elem != NULL) {
        DestroyList(Lists.elem[pos].L);
    }

    for (int i = pos; i < Lists.length - 1; ++i) {
        Lists.elem[i] = Lists.elem[i + 1];
    }

    Lists.length--;
    Lists.elem[Lists.length].name[0] = '\0';
    Lists.elem[Lists.length].L.elem = NULL;
    Lists.elem[Lists.length].L.length = 0;
    Lists.elem[Lists.length].L.listsize = 0;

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
status SortList(SqList &L)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    for (int i = 0; i < L.length - 1; ++i) {
        for (int j = 0; j < L.length - 1 - i; ++j) {
            if (L.elem[j] > L.elem[j + 1]) {
                ElemType t = L.elem[j];
                L.elem[j] = L.elem[j + 1];
                L.elem[j + 1] = t;
            }
        }
    }
    return OK;
}

status MaxSubArray(SqList L, ElemType &ans)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    if (L.length <= 0) {
        return ERROR;
    }
    ElemType cur = L.elem[0];
    ans = L.elem[0];
    for (int i = 1; i < L.length; ++i) {
        cur = (cur + L.elem[i] > L.elem[i]) ? cur + L.elem[i] : L.elem[i];
        ans = (ans > cur) ? ans : cur;
    }
    return OK;
}

status SubArrayNum(SqList L, ElemType k, int &cnt)
{
    if (L.elem == NULL) {
        return INFEASIBLE;
    }
    if (L.length <= 0) {
        return ERROR;
    }
    cnt = 0;
    for (int i = 0; i < L.length; ++i) {
        int sum = 0;
        for (int j = i; j < L.length; ++j) {
            sum += L.elem[j];
            if (sum == k) {
                cnt++;
            }
        }
    }
    return OK;
}

/* ================= 菜单动作实现 ================= */
void OpInitList(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    status ret = InitList(*L);
    printf("InitList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpDestroyList(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    status ret = DestroyList(*L);
    printf("DestroyList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpClearList(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    status ret = ClearList(*L);
    printf("ClearList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpListEmpty(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    status ret = ListEmpty(*L);
    if (ret == TRUE) {
        printf("当前表为空。返回：TRUE(%d)\n", ret);
    } else if (ret == FALSE) {
        printf("当前表非空。返回：FALSE(%d)\n", ret);
    } else {
        printf("ListEmpty 返回：INFEASIBLE(%d)\n", ret);
    }
}

void OpListLength(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    status len = ListLength(*L);
    if (len == INFEASIBLE) {
        printf("ListLength 返回：INFEASIBLE(%d)\n", len);
    } else {
        printf("当前表长度为：%d\n", len);
    }
}

void OpGetElem(void)
{
    SqList *L = CurrentList();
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
    SqList *L = CurrentList();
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
    SqList *L = CurrentList();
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
    SqList *L = CurrentList();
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
    SqList *L = CurrentList();
    if (L == NULL) return;
    int i;
    ElemType e;
    printf("请输入插入位置 i 和元素 e，例如：1 99：");
    scanf("%d%d", &i, &e);
    status ret = ListInsert(*L, i, e);
    printf("ListInsert 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) ListTraverse(*L);
}

void OpListDelete(void)
{
    SqList *L = CurrentList();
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
    SqList *L = CurrentList();
    if (L == NULL) return;
    status ret = ListTraverse(*L);
    if (ret != OK) {
        printf("ListTraverse 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpSaveList(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    char filename[FILE_NAME_LEN];
    printf("请输入保存文件名：");
    scanf("%127s", filename);
    status ret = SaveList(*L, filename);
    printf("SaveList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpLoadList(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    char filename[FILE_NAME_LEN];
    printf("请输入加载文件名：");
    scanf("%127s", filename);
    status ret = LoadList(*L, filename);
    printf("LoadList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == INFEASIBLE) {
        printf("说明：LoadList 要求当前线性表不存在。若要加载，请先 DestroyList 当前表。\n");
    }
}

void OpAddList(void)
{
    char name[NAME_LEN];
    printf("请输入新线性表名称：");
    scanf("%63s", name);
    status ret = AddList(gLists, name);
    printf("AddList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) {
        gCurrent = gLists.length - 1;
        printf("已自动切换到新表：%s\n", gLists.elem[gCurrent].name);
    }
}

void OpRemoveList(void)
{
    char name[NAME_LEN];
    printf("请输入要移除的线性表名称：");
    scanf("%63s", name);
    status ret = RemoveList(gLists, name);
    printf("RemoveList 返回：%s(%d)\n", StatusText(ret), ret);
}

void OpLocateList(void)
{
    char name[NAME_LEN];
    printf("请输入要查找的线性表名称：");
    scanf("%63s", name);
    int pos = LocateList(gLists, name);
    if (pos == 0) {
        printf("名称为 %s 的线性表不存在，返回 0。\n", name);
    } else {
        printf("名称为 %s 的线性表逻辑序号为：%d\n", name, pos);
    }
}

void OpSwitchList(void)
{
    char name[NAME_LEN];
    printf("请输入要切换到的线性表名称：");
    scanf("%63s", name);
    int pos = LocateList(gLists, name);
    if (pos == 0) {
        printf("名称为 %s 的线性表不存在。\n", name);
    } else {
        gCurrent = pos - 1;
        printf("已切换到：%s\n", gLists.elem[gCurrent].name);
    }
}

void OpShowLists(void)
{
    ShowAllLists();
}

void OpSortList(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    status ret = SortList(*L);
    printf("SortList 返回：%s(%d)\n", StatusText(ret), ret);
    if (ret == OK) ListTraverse(*L);
}

void OpMaxSubArray(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    ElemType ans;
    status ret = MaxSubArray(*L, ans);
    if (ret == OK) {
        printf("最大连续子数组和为：%d\n", ans);
    } else {
        printf("MaxSubArray 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

void OpSubArrayNum(void)
{
    SqList *L = CurrentList();
    if (L == NULL) return;
    ElemType k;
    int cnt;
    printf("请输入 K：");
    scanf("%d", &k);
    status ret = SubArrayNum(*L, k, cnt);
    if (ret == OK) {
        printf("和为 %d 的连续子数组个数为：%d\n", k, cnt);
    } else {
        printf("SubArrayNum 返回：%s(%d)\n", StatusText(ret), ret);
    }
}

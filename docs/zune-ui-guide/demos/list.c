/*
    Demonstration for the Zune UI Guide page "List".

    A "Bookmarks" window, as a web browser shows it: a list with two
    columns, Name and Address, under a title row, and buttons beside it.

    - Open and Remove are available only while an entry is selected.
    - Double-click on an entry, or Return in the list, opens it.
    - Add appends an entry and selects it; Sort sorts by name.

    Nothing is opened: the program reports the entry.

    Usage: list [MULTI] [EMPTY] [MANY] [LOG <file>]
      MULTI  several entries can be selected (Shift+click, or click
             with the multi-select qualifier)
      EMPTY  start with no entries
      MANY   start with 500 entries, added with MUIA_List_Quiet
      LOG    appends a line for every selection, action and focus change
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <aros/asmcall.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/utility.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum { ID_OPEN = 1, ID_ADD, ID_REMOVE, ID_SORT, ID_CLOSE, ID_ACTIVE, ID_SELECT, ID_FOCUS };

struct Bookmark {
    char name[48];
    char address[80];
};

static Object *app, *win, *lv, *lst, *b_open, *b_add, *b_remove, *b_sort, *b_close;
static BPTR logfh;
static BOOL multi;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* The list keeps its own copy of every entry. */
AROS_UFH3S(APTR, construct_func,
    AROS_UFHA(struct Hook *, h, A0),
    AROS_UFHA(APTR, pool, A2),
    AROS_UFHA(struct Bookmark *, src, A1))
{
    AROS_USERFUNC_INIT
    struct Bookmark *b = AllocPooled(pool, sizeof(*b));
    if (b)
        *b = *src;
    return b;
    AROS_USERFUNC_EXIT
}

AROS_UFH3S(void, destruct_func,
    AROS_UFHA(struct Hook *, h, A0),
    AROS_UFHA(APTR, pool, A2),
    AROS_UFHA(struct Bookmark *, b, A1))
{
    AROS_USERFUNC_INIT
    FreePooled(pool, b, sizeof(*b));
    AROS_USERFUNC_EXIT
}

/* One string per column; with entry == NULL, the titles. */
AROS_UFH3S(LONG, display_func,
    AROS_UFHA(struct Hook *, h, A0),
    AROS_UFHA(char **, columns, A2),
    AROS_UFHA(struct Bookmark *, b, A1))
{
    AROS_USERFUNC_INIT
    if (b) {
        columns[0] = b->name;
        columns[1] = b->address;
    } else {
        columns[0] = "\33bName";
        columns[1] = "\33bAddress";
    }
    return 0;
    AROS_USERFUNC_EXIT
}

AROS_UFH3S(LONG, compare_func,
    AROS_UFHA(struct Hook *, h, A0),
    AROS_UFHA(struct Bookmark *, b2, A2),
    AROS_UFHA(struct Bookmark *, b1, A1))
{
    AROS_USERFUNC_INIT
    return Stricmp(b1->name, b2->name);
    AROS_USERFUNC_EXIT
}

static struct Hook construct_hook = { { NULL, NULL }, (HOOKFUNC)construct_func, NULL, NULL };
static struct Hook destruct_hook = { { NULL, NULL }, (HOOKFUNC)destruct_func, NULL, NULL };
static struct Hook display_hook = { { NULL, NULL }, (HOOKFUNC)display_func, NULL, NULL };
static struct Hook compare_hook = { { NULL, NULL }, (HOOKFUNC)compare_func, NULL, NULL };

static const struct Bookmark start[] = {
    { "AROS Research Initiative", "https://aros.sourceforge.io/" },
    { "AROS World forum", "https://arosworld.org/" },
    { "Aminet", "https://aminet.net/" },
    { "AROS Archives", "https://archives.arosworld.org/" },
    { "Amiga style guide (1991)", "https://amigaos.exec.pl/" },
    { "Weather", "https://example.org/weather" },
    { "News", "https://example.org/news" },
};

/* Is entry pos selected? MUIM_List_NextSelected is not used for this:
   when no entry is selected, it returns the active entry. */
static BOOL is_selected(LONG pos)
{
    LONG state = MUIV_List_Select_Off;
    DoMethod(lst, MUIM_List_Select, pos, MUIV_List_Select_Ask, (IPTR)&state);
    return state == MUIV_List_Select_On;
}

static int count_selected(void)
{
    IPTR n = 0;
    LONG i;
    int count = 0;
    get(lst, MUIA_List_Entries, &n);
    for (i = 0; i < (LONG)n; i++)
        if (is_selected(i))
            count++;
    return count;
}

static void update_buttons(void)
{
    IPTR act = MUIV_List_Active_Off;
    BOOL any;

    get(lst, MUIA_List_Active, &act);
    if (multi)
        any = count_selected() > 0 || act != (IPTR)MUIV_List_Active_Off;
    else
        any = act != (IPTR)MUIV_List_Active_Off;
    set(b_open, MUIA_Disabled, act == (IPTR)MUIV_List_Active_Off);
    set(b_remove, MUIA_Disabled, !any);
}

static void report_entry(const char *what)
{
    static char line[160];
    struct Bookmark *b = NULL;
    DoMethod(lst, MUIM_List_GetEntry, MUIV_List_GetEntry_Active, (IPTR)&b);
    snprintf(line, sizeof(line), "%s: %s", what, b ? b->name : "(none)");
    logline(line);
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL empty = FALSE, many = FALSE;
    int k, running = 1, rc = 0, added = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "MULTI"))
            multi = TRUE;
        else if (!strcmp(argv[k], "EMPTY"))
            empty = TRUE;
        else if (!strcmp(argv[k], "MANY"))
            many = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"List",
        MUIA_Application_Base, (IPTR)"ZUIGLIST",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Bookmarks",
            MUIA_Window_ID, MAKE_ID('Z', 'L', 'S', 'T'),
            MUIA_Window_Width, MUIV_Window_Width_Visible(55),
            MUIA_Window_Height, MUIV_Window_Height_Visible(40),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(lv = ListviewObject,
                        MUIA_Listview_MultiSelect, multi ? MUIV_Listview_MultiSelect_Default
                                                         : MUIV_Listview_MultiSelect_None,
                        MUIA_CycleChain, 1,
                        MUIA_Listview_List, (IPTR)(lst = ListObject,
                            InputListFrame,
                            MUIA_List_Format, (IPTR)"BAR,",
                            MUIA_List_Title, TRUE,
                            MUIA_List_ConstructHook, (IPTR)&construct_hook,
                            MUIA_List_DestructHook, (IPTR)&destruct_hook,
                            MUIA_List_DisplayHook, (IPTR)&display_hook,
                            MUIA_List_CompareHook, (IPTR)&compare_hook,
                        End),
                    End),
                    Child, (IPTR)(VGroup, MUIA_HorizWeight, 0,
                        Child, (IPTR)(b_open = SimpleButton("_Open")),
                        Child, (IPTR)(b_add = SimpleButton("_Add")),
                        Child, (IPTR)(b_remove = SimpleButton("_Remove")),
                        Child, (IPTR)(b_sort = SimpleButton("_Sort")),
                        Child, (IPTR)VSpace(0),
                    End),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(HGroup, MUIA_HorizWeight, 0,
                        Child, (IPTR)(b_close = SimpleButton("C_lose")),
                    End),
                End),
            End),
        End),
    End;

    if (!app) {
        PutStr("could not create the application\n");
        rc = 20;
        goto out;
    }

    if (!empty) {
        set(lst, MUIA_List_Quiet, TRUE);
        if (many) {
            struct Bookmark b;
            for (k = 0; k < 500; k++) {
                snprintf(b.name, sizeof(b.name), "Page %03d", k + 1);
                snprintf(b.address, sizeof(b.address), "https://example.org/page/%d", k + 1);
                DoMethod(lst, MUIM_List_InsertSingle, (IPTR)&b, MUIV_List_Insert_Bottom);
            }
        } else
            for (k = 0; k < (int)(sizeof(start) / sizeof(start[0])); k++)
                DoMethod(lst, MUIM_List_InsertSingle, (IPTR)&start[k], MUIV_List_Insert_Bottom);
        set(lst, MUIA_List_Quiet, FALSE);
    }
    update_buttons();

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(lst, MUIM_Notify, MUIA_List_Active, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_ACTIVE);
    DoMethod(lst, MUIM_Notify, MUIA_Listview_SelectChange, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SELECT);
    DoMethod(lv, MUIM_Notify, MUIA_Listview_SelectChange, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SELECT);
    DoMethod(lv, MUIM_Notify, MUIA_Listview_DoubleClick, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_OPEN);
    DoMethod(b_open, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_OPEN);
    DoMethod(b_add, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_ADD);
    DoMethod(b_remove, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_REMOVE);
    DoMethod(b_sort, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SORT);
    DoMethod(b_close, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_ACTIVE: {
            static char line[40];
            IPTR act = 0;
            get(lst, MUIA_List_Active, &act);
            snprintf(line, sizeof(line), "active: %ld", (long)(LONG)act);
            logline(line);
            update_buttons();
            break;
        }
        case ID_SELECT: {
            static char line[200];
            snprintf(line, sizeof(line), "selected: %d", count_selected());
            logline(line);
            update_buttons();
            break;
        }
        case ID_OPEN:
            report_entry("open");
            break;
        case ID_ADD: {
            struct Bookmark b;
            snprintf(b.name, sizeof(b.name), "New bookmark %d", ++added);
            strcpy(b.address, "https://example.org/");
            DoMethod(lst, MUIM_List_InsertSingle, (IPTR)&b, MUIV_List_Insert_Bottom);
            set(lst, MUIA_List_Active, MUIV_List_Active_Bottom);
            report_entry("add");
            break;
        }
        case ID_REMOVE:
            report_entry("remove");
            if (multi) {
                /* Remove the selected entries from the end, so the
                   positions of the others stay valid. With none
                   selected, remove the active entry. */
                IPTR n = 0;
                LONG i;
                if (count_selected() == 0)
                    DoMethod(lst, MUIM_List_Remove, MUIV_List_Remove_Active);
                else {
                    get(lst, MUIA_List_Entries, &n);
                    for (i = (LONG)n - 1; i >= 0; i--)
                        if (is_selected(i))
                            DoMethod(lst, MUIM_List_Remove, i);
                }
            } else
                DoMethod(lst, MUIM_List_Remove, MUIV_List_Remove_Active);
            update_buttons();
            break;
        case ID_SORT:
            DoMethod(lst, MUIM_List_Sort);
            logline("sort");
            break;
        case ID_CLOSE:
            logline("close");
            running = 0;
            break;
        case ID_FOCUS: {
            static char line[40];
            Object *a = NULL;
            const char *n = "none";
            get(win, MUIA_Window_ActiveObject, &a);
            if (a == lv) n = "listview";
            else if (a == lst) n = "list";
            else if (a == b_open) n = "Open";
            else if (a == b_add) n = "Add";
            else if (a == b_remove) n = "Remove";
            else if (a == b_sort) n = "Sort";
            else if (a == b_close) n = "Close";
            else if (a) n = "other";
            snprintf(line, sizeof(line), "focus: %s", n);
            logline(line);
            break;
        }
        case MUIV_Application_ReturnID_Quit:
            running = 0;
            break;
        }
        if (running && sigs) {
            sigs = Wait(sigs | SIGBREAKF_CTRL_C);
            if (sigs & SIGBREAKF_CTRL_C)
                running = 0;
        }
    }

out:
    if (app)
        MUI_DisposeObject(app);
    CloseLibrary(MUIMasterBase);
    if (logfh)
        Close(logfh);
    return rc;
}

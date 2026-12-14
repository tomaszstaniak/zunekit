/*
    Demonstration for the Zune UI Guide pages "Window" and "Menus".

    A "Notes" window:

    - a list of notes, New and Delete buttons and a status line;
    - a menu strip: Project, Edit, View and Settings;
    - a context menu on the list;
    - a Settings window that opens over the main window;
    - a question before closing when the notes have changed.

    Nothing is stored: Save only waits a moment, with the window asleep.

    Usage: window [NOSIZE] [LOG <file>]
      NOSIZE  no default size: the window opens as small as its contents
      LOG     appends a line for every menu choice, window event and action
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <libraries/gadtools.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum {
    ID_NEW = 1, ID_OPEN, ID_SAVE, ID_ABOUT, ID_QUIT,
    ID_CUT, ID_COPY, ID_PASTE,
    ID_WRAP, ID_SMALL, ID_MEDIUM, ID_LARGE,
    ID_SETTINGS,
    ID_DELETE, ID_CLOSE, ID_SET_SAVE, ID_SET_USE, ID_SET_CANCEL,
    ID_CTX_OPEN, ID_CTX_DELETE, ID_ACTIVE
};

/* Items 0-1 of View are Word wrap and the bar; Small, Medium and Large
   (items 2-4) exclude each other. */
#define EXCL(a, b) ((1 << (a)) | (1 << (b)))

static struct NewMenu menu[] = {
    { NM_TITLE, (STRPTR)"Project",      NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"New",          (STRPTR)"N", 0, 0, (APTR)ID_NEW },
    { NM_ITEM,  (STRPTR)"Open...",      (STRPTR)"O", 0, 0, (APTR)ID_OPEN },
    { NM_ITEM,  (STRPTR)"Save",         (STRPTR)"S", 0, 0, (APTR)ID_SAVE },
    { NM_ITEM,  NM_BARLABEL,            NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"About...",     NULL, 0, 0, (APTR)ID_ABOUT },
    { NM_ITEM,  NM_BARLABEL,            NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"Quit",         (STRPTR)"Q", 0, 0, (APTR)ID_QUIT },

    { NM_TITLE, (STRPTR)"Edit",         NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"Cut",          (STRPTR)"X", 0, 0, (APTR)ID_CUT },
    { NM_ITEM,  (STRPTR)"Copy",         (STRPTR)"C", 0, 0, (APTR)ID_COPY },
    { NM_ITEM,  (STRPTR)"Paste",        (STRPTR)"V", NM_ITEMDISABLED, 0, (APTR)ID_PASTE },

    { NM_TITLE, (STRPTR)"View",         NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"Word wrap",    NULL, CHECKIT | MENUTOGGLE | CHECKED, 0, (APTR)ID_WRAP },
    { NM_ITEM,  NM_BARLABEL,            NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"Small text",   NULL, CHECKIT, EXCL(3, 4), (APTR)ID_SMALL },
    { NM_ITEM,  (STRPTR)"Medium text",  NULL, CHECKIT | CHECKED, EXCL(2, 4), (APTR)ID_MEDIUM },
    { NM_ITEM,  (STRPTR)"Large text",   NULL, CHECKIT, EXCL(2, 3), (APTR)ID_LARGE },

    { NM_TITLE, (STRPTR)"Settings",     NULL, 0, 0, NULL },
    { NM_ITEM,  (STRPTR)"Settings...",  NULL, 0, 0, (APTR)ID_SETTINGS },

    { NM_END,   NULL, NULL, 0, 0, NULL }
};

static const char *start_notes[] = {
    "Shopping", "Ideas for the garden", "Call the bank", NULL
};
static const char *sorts[] = { "Title", "Date", NULL };

static Object *app, *win, *setwin, *strip, *lv, *lst, *status, *b_new, *b_delete;
static Object *ctx_open, *ctx_delete, *c_confirm, *c_sort, *b_ssave, *b_suse, *b_scancel;
static BPTR logfh;
static BOOL changed;
static int counter;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static BOOL checked(ULONG id)
{
    Object *item = (Object *)DoMethod(strip, MUIM_FindUData, id);
    IPTR v = 0;
    if (item)
        get(item, MUIA_Menuitem_Checked, &v);
    return v != 0;
}

static void update(void)
{
    static char line[60];
    IPTR n = 0, a = MUIV_List_Active_Off;
    get(lst, MUIA_List_Entries, &n);
    get(lst, MUIA_List_Active, &a);
    snprintf(line, sizeof(line), "%ld notes%s", (long)n, changed ? ", not saved" : "");
    set(status, MUIA_Text_Contents, (IPTR)line);
    set(b_delete, MUIA_Disabled, a == (IPTR)MUIV_List_Active_Off);
    set(ctx_delete, MUIA_Menuitem_Enabled, a != (IPTR)MUIV_List_Active_Off);
}

static void save(void)
{
    set(status, MUIA_Text_Contents, (IPTR)"Saving...");
    set(app, MUIA_Application_Sleep, TRUE);
    Delay(150);
    set(app, MUIA_Application_Sleep, FALSE);
    changed = FALSE;
    update();
    logline("save");
}

/* TRUE when the window may close */
static BOOL may_close(void)
{
    LONG r;
    if (!changed)
        return TRUE;
    r = MUI_Request(app, win, 0, (STRPTR)"Notes", (STRPTR)"_Save|_Don't save|_Cancel",
                    (STRPTR)"The notes have changed.\nSave them before closing?");
    logline(r == 1 ? "close: save" : r == 2 ? "close: don't save" : "close: cancel");
    if (r == 1)
        save();
    return r != 0;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    int k, running = 1, rc = 0;
    BOOL nosize = FALSE;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "NOSIZE"))
            nosize = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    strip = MUI_MakeObject(MUIO_MenustripNM, (IPTR)menu, 0);

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Notes",
        MUIA_Application_Base, (IPTR)"ZUIGWINDOW",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Notes",
            MUIA_Window_ScreenTitle, (IPTR)"Notes 1.0, a Zune UI Guide demonstration",
            MUIA_Window_ID, MAKE_ID('Z', 'W', 'I', 'N'),
            MUIA_Window_Menustrip, (IPTR)strip,
            /* A list has a small default size: give the window room. */
            MUIA_Window_Width, nosize ? MUIV_Window_Width_Default : MUIV_Window_Width_Visible(40),
            MUIA_Window_Height, nosize ? MUIV_Window_Height_Default : MUIV_Window_Height_Visible(50),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(lv = ListviewObject,
                    MUIA_CycleChain, 1,
                    MUIA_ContextMenu, (IPTR)(MenustripObject,
                        Child, (IPTR)(MenuObjectT((IPTR)"Note"),
                            Child, (IPTR)(ctx_open = MenuitemObject,
                                MUIA_Menuitem_Title, (IPTR)"Open",
                            End),
                            Child, (IPTR)(ctx_delete = MenuitemObject,
                                MUIA_Menuitem_Title, (IPTR)"Delete",
                            End),
                        End),
                    End),
                    MUIA_Listview_List, (IPTR)(lst = ListObject,
                        InputListFrame,
                        MUIA_List_ConstructHook, MUIV_List_ConstructHook_String,
                        MUIA_List_DestructHook, MUIV_List_DestructHook_String,
                    End),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_new = SimpleButton("_New")),
                    Child, (IPTR)(b_delete = SimpleButton("_Delete")),
                    Child, (IPTR)HSpace(0),
                End),
                Child, (IPTR)(status = TextObject,
                    MUIA_Text_Contents, (IPTR)"",
                End),
            End),
        End),

        SubWindow, (IPTR)(setwin = WindowObject,
            MUIA_Window_Title, (IPTR)"Notes settings",
            MUIA_Window_ID, MAKE_ID('Z', 'W', 'S', 'E'),
            MUIA_Window_LeftEdge, MUIV_Window_LeftEdge_Centered,
            MUIA_Window_TopEdge, MUIV_Window_TopEdge_Centered,
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label1("_Sort by"),
                    Child, (IPTR)(c_sort = MUI_MakeObject(MUIO_Cycle, (IPTR)"_Sort by", (IPTR)sorts)),
                    Child, (IPTR)(c_confirm = MUI_MakeObject(MUIO_Checkmark, (IPTR)"C_onfirm deleting")),
                    Child, (IPTR)LLabel1("C_onfirm deleting"),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_ssave = SimpleButton("Sa_ve")),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_suse = SimpleButton("_Use")),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_scancel = SimpleButton("_Cancel")),
                End),
            End),
        End),
    End;

    if (!app) {
        PutStr("could not create the application\n");
        rc = 20;
        goto out;
    }

    /* Settings opens centred over the main window. */
    set(setwin, MUIA_Window_RefWindow, (IPTR)win);
    set(c_confirm, MUIA_CycleChain, 1);
    DoMethod(lst, MUIM_List_Insert, (IPTR)start_notes, -1, MUIV_List_Insert_Bottom);
    counter = 3;

    set(b_ssave, MUIA_CycleChain, 1);
    set(b_suse, MUIA_CycleChain, 1);
    set(b_scancel, MUIA_CycleChain, 1);
    DoMethod(b_ssave, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_SAVE);
    DoMethod(b_suse, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_USE);
    DoMethod(b_scancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_CANCEL);

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);
    DoMethod(setwin, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_CANCEL);
    DoMethod(b_new, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_NEW);
    DoMethod(b_delete, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_DELETE);
    DoMethod(lst, MUIM_Notify, MUIA_List_Active, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_ACTIVE);
    DoMethod(lv, MUIM_Notify, MUIA_Listview_DoubleClick, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CTX_OPEN);
    DoMethod(ctx_open, MUIM_Notify, MUIA_Menuitem_Trigger, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CTX_OPEN);
    DoMethod(ctx_delete, MUIM_Notify, MUIA_Menuitem_Trigger, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CTX_DELETE);

    /* Keys go to the list while no other object has the focus. */
    set(win, MUIA_Window_DefaultObject, (IPTR)lv);
    update();
    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        static char line[80];
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_NEW: {
            static char title[32];
            snprintf(title, sizeof(title), "Note %d", ++counter);
            DoMethod(lst, MUIM_List_InsertSingle, (IPTR)title, MUIV_List_Insert_Bottom);
            set(lst, MUIA_List_Active, MUIV_List_Active_Bottom);
            changed = TRUE;
            update();
            logline("new");
            break;
        }
        case ID_DELETE:
        case ID_CTX_DELETE:
            DoMethod(lst, MUIM_List_Remove, MUIV_List_Remove_Active);
            changed = TRUE;
            update();
            logline(id == ID_DELETE ? "delete" : "context: delete");
            break;
        case ID_CTX_OPEN:
        case ID_OPEN: {
            char *e = NULL;
            DoMethod(lst, MUIM_List_GetEntry, MUIV_List_GetEntry_Active, (IPTR)&e);
            snprintf(line, sizeof(line), "%s: %s", id == ID_OPEN ? "menu: open" : "open",
                     e ? e : "(none)");
            logline(line);
            break;
        }
        case ID_ACTIVE:
            update();
            break;
        case ID_SAVE:
            save();
            break;
        case ID_ABOUT:
            logline("menu: about");
            MUI_Request(app, win, 0, (STRPTR)"About Notes", (STRPTR)"_OK",
                        (STRPTR)"\33cNotes 1.0\n\nA Zune UI Guide demonstration.");
            break;
        case ID_CUT:
        case ID_COPY:
        case ID_PASTE:
            snprintf(line, sizeof(line), "menu: %s",
                     id == ID_CUT ? "cut" : id == ID_COPY ? "copy" : "paste");
            logline(line);
            break;
        case ID_WRAP:
        case ID_SMALL:
        case ID_MEDIUM:
        case ID_LARGE:
            snprintf(line, sizeof(line), "menu: view wrap %d small %d medium %d large %d",
                     checked(ID_WRAP), checked(ID_SMALL), checked(ID_MEDIUM), checked(ID_LARGE));
            logline(line);
            break;
        case ID_SETTINGS:
            logline("menu: settings");
            set(setwin, MUIA_Window_Open, TRUE);
            break;
        case ID_SET_SAVE:
        case ID_SET_USE:
        case ID_SET_CANCEL: {
            IPTR s = 0, c = 0;
            get(c_sort, MUIA_Cycle_Active, &s);
            get(c_confirm, MUIA_Selected, &c);
            snprintf(line, sizeof(line), "settings %s: sort %ld confirm %ld",
                     id == ID_SET_SAVE ? "save" : id == ID_SET_USE ? "use" : "cancel",
                     (long)s, (long)c);
            logline(line);
            set(setwin, MUIA_Window_Open, FALSE);
            break;
        }
        case ID_CLOSE:
        case ID_QUIT:
            logline(id == ID_QUIT ? "menu: quit" : "close request");
            if (may_close())
                running = 0;
            break;
        case MUIV_Application_ReturnID_Quit:
            if (may_close())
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

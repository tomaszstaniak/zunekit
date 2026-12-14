/*
    Demonstration for the Zune UI Guide page "Buttons and actions".

    The main window opens four small windows, one per pattern:

    1. Save as: a file name and [Save] ... [Cancel]. Return in the name
       field saves, since the name is all the window asks for; Esc and the
       close gadget cancel.
    2. Settings: ... [Save] [Use] [Cancel], grouped at the right as in
       AROS's preferences windows. The close gadget and Esc cancel.
    3. Copy: a task with [Stop] while it runs and [Close] once it ended.
    4. Quit with unsaved changes: a requester with Save, Discard and Cancel.

    Nothing is saved or copied: each window only reports what was chosen.

    Usage: actions [LOG <file>]
      LOG  appends a line for every action chosen, for tests driven from
           outside.
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum {
    ID_OPEN_SAVE = 1, ID_OPEN_SETTINGS, ID_OPEN_COPY, ID_QUIT_ASK,
    ID_SAVE, ID_SAVE_CANCEL,
    ID_SET_SAVE, ID_SET_USE, ID_SET_CANCEL,
    ID_COPY_STOP, ID_COPY_CLOSE,
};

static Object *app, *wmain, *t_status;
static Object *wsave, *s_name, *b_save;
static Object *wset, *cb_backup;
static Object *wcopy, *g_copy, *t_copy, *pg_buttons, *b_stop, *b_close;
static BPTR logfh;
static int copying = -1;   /* -1: not running, else files done */

static void report(const char *what)
{
    set(t_status, MUIA_Text_Contents, what);
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static void copy_step(void)
{
    static char line[60];
    if (copying < 0)
        return;
    copying++;
    set(g_copy, MUIA_Gauge_Current, copying);
    snprintf(line, sizeof(line), "Copying file %d of 50", copying);
    set(t_copy, MUIA_Text_Contents, line);
    if (copying >= 50) {
        copying = -1;
        set(t_copy, MUIA_Text_Contents, "Done: 50 files copied.");
        set(pg_buttons, MUIA_Group_ActivePage, 1);    /* Stop becomes Close */
        report("copy: done");
    }
}

int main(int argc, char **argv)
{
    Object *b_open_save, *b_open_set, *b_open_copy, *b_quit, *b_cancel;
    Object *b_set_save, *b_set_use, *b_set_cancel;
    ULONG sigs = 0;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++)
        if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Actions",
        MUIA_Application_Base, (IPTR)"ZUIGACTIONS",

        SubWindow, (IPTR)(wmain = WindowObject,
            MUIA_Window_Title, (IPTR)"Buttons and actions",
            MUIA_Window_ID, MAKE_ID('Z', 'A', 'C', 'T'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(b_open_save = SimpleButton("Save _as...")),
                Child, (IPTR)(b_open_set = SimpleButton("_Settings...")),
                Child, (IPTR)(b_open_copy = SimpleButton("_Copy files")),
                Child, (IPTR)(b_quit = SimpleButton("_Quit")),
                Child, (IPTR)(t_status = TextObject, TextFrame,
                    MUIA_Text_Contents, (IPTR)"The document has unsaved changes.",
                End),
            End),
        End),

        /* 1. Save as: the action is named after what it does. */
        SubWindow, (IPTR)(wsave = WindowObject,
            MUIA_Window_Title, (IPTR)"Save as",
            MUIA_Window_ID, MAKE_ID('Z', 'A', 'S', 'V'),
            MUIA_Window_Width, MUIV_Window_Width_Visible(25),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)Label2("_Name"),
                    Child, (IPTR)(s_name = StringObject, StringFrame,
                        MUIA_String_Contents, (IPTR)"Letter",
                        MUIA_ControlChar, 'n',
                        MUIA_CycleChain, 1,
                    End),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_save = SimpleButton("_Save")),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_cancel = SimpleButton("_Cancel")),
                End),
            End),
        End),

        /* 2. Settings: Save keeps them, Use only for this session. */
        SubWindow, (IPTR)(wset = WindowObject,
            MUIA_Window_Title, (IPTR)"Settings",
            MUIA_Window_ID, MAKE_ID('Z', 'A', 'S', 'T'),
            MUIA_Window_Width, MUIV_Window_Width_Visible(25),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(cb_backup = MUI_MakeObject(MUIO_Checkmark,
                                                            (IPTR)"_Keep a backup copy")),
                    Child, (IPTR)LLabel1("_Keep a backup copy"),
                    Child, (IPTR)HSpace(0),
                End),
                /* As AROS's preferences windows (Zune's PrefsWindow):
                   Save, Use and Cancel together at the right. */
                Child, (IPTR)(HGroup,
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(HGroup, MUIA_Group_SameWidth, TRUE,
                        Child, (IPTR)(b_set_save = SimpleButton("_Save")),
                        Child, (IPTR)(b_set_use = SimpleButton("_Use")),
                        Child, (IPTR)(b_set_cancel = SimpleButton("_Cancel")),
                    End),
                End),
            End),
        End),

        /* 3. A running task: Stop, then Close. */
        SubWindow, (IPTR)(wcopy = WindowObject,
            MUIA_Window_Title, (IPTR)"Copying files",
            MUIA_Window_ID, MAKE_ID('Z', 'A', 'C', 'P'),
            MUIA_Window_Width, MUIV_Window_Width_Visible(30),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(g_copy = GaugeObject, GaugeFrame,
                    MUIA_Gauge_Horiz, TRUE,
                    MUIA_Gauge_Max, 50,
                    MUIA_Gauge_InfoText, (IPTR)"",
                End),
                Child, (IPTR)(t_copy = TextObject, End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(pg_buttons = VGroup, MUIA_Group_PageMode, TRUE,
                        Child, (IPTR)(b_stop = SimpleButton("_Stop")),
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

    {
        Object *chain[] = { b_open_save, b_open_set, b_open_copy, b_quit, b_save, b_cancel,
                            cb_backup, b_set_save, b_set_use, b_set_cancel, b_stop, b_close };
        for (k = 0; k < (int)(sizeof(chain) / sizeof(chain[0])); k++)
            set(chain[k], MUIA_CycleChain, 1);
    }
    set(wsave, MUIA_Window_ActiveObject, (IPTR)s_name);

    DoMethod(wmain, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_QUIT_ASK);
    DoMethod(b_open_save, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_OPEN_SAVE);
    DoMethod(b_open_set, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_OPEN_SETTINGS);
    DoMethod(b_open_copy, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_OPEN_COPY);
    DoMethod(b_quit, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_QUIT_ASK);

    /* Return in the name field means Save; Esc and the close gadget mean
       Cancel. */
    DoMethod(s_name, MUIM_Notify, MUIA_String_Acknowledge, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE);
    DoMethod(b_save, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE_CANCEL);
    DoMethod(wsave, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE_CANCEL);

    DoMethod(b_set_save, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_SAVE);
    DoMethod(b_set_use, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_USE);
    DoMethod(b_set_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_CANCEL);
    DoMethod(wset, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SET_CANCEL);

    DoMethod(b_stop, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_COPY_STOP);
    DoMethod(b_close, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_COPY_CLOSE);
    /* While the task runs the close gadget stops it, as Stop does. */
    DoMethod(wcopy, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_COPY_CLOSE);

    set(wmain, MUIA_Window_Open, TRUE);

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_OPEN_SAVE:
            set(wsave, MUIA_Window_Open, TRUE);
            set(wsave, MUIA_Window_ActiveObject, (IPTR)s_name);
            break;
        case ID_SAVE: {
            static char line[80];
            STRPTR name = NULL;
            get(s_name, MUIA_String_Contents, &name);
            snprintf(line, sizeof(line), "save as: Save \"%s\"", name ? (char *)name : "");
            set(wsave, MUIA_Window_Open, FALSE);
            report(line);
            break;
        }
        case ID_SAVE_CANCEL:
            set(wsave, MUIA_Window_Open, FALSE);
            report("save as: Cancel");
            break;
        case ID_OPEN_SETTINGS:
            set(wset, MUIA_Window_Open, TRUE);
            break;
        case ID_SET_SAVE:
            set(wset, MUIA_Window_Open, FALSE);
            report("settings: Save (kept after a restart)");
            break;
        case ID_SET_USE:
            set(wset, MUIA_Window_Open, FALSE);
            report("settings: Use (until the program ends)");
            break;
        case ID_SET_CANCEL:
            set(wset, MUIA_Window_Open, FALSE);
            report("settings: Cancel (nothing changed)");
            break;
        case ID_OPEN_COPY:
            copying = 0;
            set(g_copy, MUIA_Gauge_Current, 0);
            set(t_copy, MUIA_Text_Contents, "Copying file 0 of 50");
            set(pg_buttons, MUIA_Group_ActivePage, 0);
            set(wcopy, MUIA_Window_Open, TRUE);
            report("copy: started");
            break;
        case ID_COPY_STOP:
            if (copying >= 0) {
                static char line[60];
                snprintf(line, sizeof(line), "Stopped: files 1-%d of 50 were copied.", copying);
                copying = -1;
                set(t_copy, MUIA_Text_Contents, line);
                set(pg_buttons, MUIA_Group_ActivePage, 1);
                report("copy: Stop");
            }
            break;
        case ID_COPY_CLOSE:
            if (copying >= 0) {
                copying = -1;
                report("copy: closed while running, stopped");
            } else {
                report("copy: Close");
            }
            set(wcopy, MUIA_Window_Open, FALSE);
            break;
        case ID_QUIT_ASK: {
            /* Save is the default (Return): it loses nothing. Cancel is the
               safe way out on the right. */
            LONG r = MUI_Request(app, wmain, 0, "Quit",
                                 "*_Save|_Discard|_Cancel",
                                 "\33cSave the changes to \"Letter\" before quitting?");
            report(r == 1 ? "quit: Save" : r == 2 ? "quit: Discard" : "quit: Cancel");
            if (r == 1 || r == 2)
                running = 0;
            break;
        }
        case MUIV_Application_ReturnID_Quit:
            running = 0;
            break;
        }
        if (running && sigs) {
            /* Pass Zune only the signals that arrived. While the copy runs,
               one file is copied every 1/10 s until input arrives. */
            ULONG got = 0;
            while (copying >= 0 && !(got = SetSignal(0, sigs) & sigs)) {
                Delay(5);
                copy_step();
            }
            if (!got) {
                got = Wait(sigs | SIGBREAKF_CTRL_C);
                if (got & SIGBREAKF_CTRL_C)
                    running = 0;
            }
            sigs = got;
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

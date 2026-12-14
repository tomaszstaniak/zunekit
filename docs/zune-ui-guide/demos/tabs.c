/*
    Demonstration for the Zune UI Guide page "Tabs".

    A "Viewer settings" window with three pages under tabs: General,
    Display and Files. Save, Use and Cancel below the tabs apply to all
    pages.

    Nothing is saved: Save and Use only report the settings.

    Usage: tabs [MANY] [LOG <file>]
      MANY   eight tabs instead of three, to show how a row of many tabs
             behaves
      LOG    appends a line for every change of page, focus change and
             action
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

enum { ID_SAVE = 1, ID_USE, ID_CANCEL, ID_PAGE, ID_FOCUS };

static const char *titles[] = { "General", "Display", "Files", NULL };
static const char *titles_many[] = {
    "General", "Display", "Files", "Keyboard", "Mouse", "Sound", "Network", "Printing", NULL
};
static const char *zooms[] = { "Fit to window", "Fit to width", "100 %", NULL };
static const char *sorts[] = { "Name", "Date", "Size", NULL };

static Object *app, *win, *reg, *b_save, *b_use, *b_cancel;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static Object *check_row(const char *label, BOOL on)
{
    Object *cb = MUI_MakeObject(MUIO_Checkmark, (IPTR)label);
    if (cb) {
        set(cb, MUIA_Selected, on);
        set(cb, MUIA_CycleChain, 1);
    }
    return HGroup,
        Child, (IPTR)cb,
        Child, (IPTR)LLabel1(label),
        Child, (IPTR)HSpace(0),
    End;
}

static Object *cycle(const char **entries)
{
    Object *o = MUI_MakeObject(MUIO_Cycle, (IPTR)NULL, (IPTR)entries);
    return o;
}

static Object *placeholder(const char *what)
{
    return VGroup,
        Child, (IPTR)VSpace(0),
        Child, (IPTR)(TextObject,
            MUIA_Text_PreParse, (IPTR)"\33c",
            MUIA_Text_Contents, (IPTR)what,
        End),
        Child, (IPTR)VSpace(0),
    End;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL many = FALSE;
    int k, running = 1, rc = 0;
    Object *general, *display, *files;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "MANY"))
            many = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    general = VGroup,
        Child, (IPTR)check_row("Open the last picture at start", TRUE),
        Child, (IPTR)check_row("Ask before deleting", TRUE),
        Child, (IPTR)check_row("Show the toolbar", TRUE),
        Child, (IPTR)VSpace(0),
    End;

    display = VGroup,
        Child, (IPTR)(ColGroup(2),
            Child, (IPTR)Label1("Zoom"),
            Child, (IPTR)cycle(zooms),
            Child, (IPTR)Label("Background"),
            Child, (IPTR)(SliderObject,
                MUIA_Numeric_Min, 0,
                MUIA_Numeric_Max, 100,
                MUIA_Numeric_Value, 20,
                MUIA_Numeric_Format, (IPTR)"%ld %% grey",
                MUIA_CycleChain, 1,
            End),
        End),
        Child, (IPTR)check_row("Smooth scaling", TRUE),
        Child, (IPTR)VSpace(0),
    End;

    files = VGroup,
        Child, (IPTR)(ColGroup(2),
            Child, (IPTR)Label1("Sort by"),
            Child, (IPTR)cycle(sorts),
        End),
        Child, (IPTR)check_row("Show hidden files", FALSE),
        Child, (IPTR)check_row("Remember the last drawer", TRUE),
        Child, (IPTR)VSpace(0),
    End;

    if (many) {
        reg = RegisterGroup(titles_many),
            MUIA_Register_Frame, TRUE,
            MUIA_CycleChain, 1,
            Child, (IPTR)general,
            Child, (IPTR)display,
            Child, (IPTR)files,
            Child, (IPTR)placeholder("Keyboard settings"),
            Child, (IPTR)placeholder("Mouse settings"),
            Child, (IPTR)placeholder("Sound settings"),
            Child, (IPTR)placeholder("Network settings"),
            Child, (IPTR)placeholder("Printing settings"),
        End;
    } else {
        reg = RegisterGroup(titles),
            MUIA_Register_Frame, TRUE,
            MUIA_CycleChain, 1,
            Child, (IPTR)general,
            Child, (IPTR)display,
            Child, (IPTR)files,
        End;
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Tabs",
        MUIA_Application_Base, (IPTR)"ZUIGTABS",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Viewer settings",
            MUIA_Window_ID, MAKE_ID('Z', 'T', 'A', 'B'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)reg,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(HGroup, MUIA_Group_SameWidth, TRUE,
                        Child, (IPTR)(b_save = SimpleButton("_Save")),
                        Child, (IPTR)(b_use = SimpleButton("_Use")),
                        Child, (IPTR)(b_cancel = SimpleButton("_Cancel")),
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

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(reg, MUIM_Notify, MUIA_Group_ActivePage, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_PAGE);
    DoMethod(b_save, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE);
    DoMethod(b_use, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_USE);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_PAGE: {
            static char line[40];
            IPTR p = 0;
            get(reg, MUIA_Group_ActivePage, &p);
            snprintf(line, sizeof(line), "page: %ld", (long)p);
            logline(line);
            break;
        }
        case ID_SAVE:
            logline("save");
            running = 0;
            break;
        case ID_USE:
            logline("use");
            running = 0;
            break;
        case ID_CANCEL:
            logline("cancel");
            running = 0;
            break;
        case ID_FOCUS: {
            static char line[40];
            Object *a = NULL;
            const char *n = "none";
            get(win, MUIA_Window_ActiveObject, &a);
            if (a == reg) n = "register";
            else if (a == b_save) n = "Save";
            else if (a == b_use) n = "Use";
            else if (a == b_cancel) n = "Cancel";
            else if (a) n = "a control on a page";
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

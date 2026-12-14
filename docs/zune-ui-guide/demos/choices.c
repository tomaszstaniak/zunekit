/*
    Demonstration for the Zune UI Guide pages "Cycle (choice of one)" and
    "Radio buttons".

    A "Print" window:

    - Pages: radio buttons for All, Current page and Range; the range
      field is available only while Range is chosen.
    - Orientation: two radio buttons in a row.
    - Printer and Paper size: cycles.

    Nothing is printed: Print only reports the choices.

    Usage: choices [CYCLES] [MANY] [LOG <file>]
      CYCLES  every choice as a cycle, for comparison
      MANY    a paper list of fifteen sizes
      LOG     appends a line for every change, focus change and action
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

enum { ID_PRINT = 1, ID_CANCEL, ID_PAGES, ID_CHANGE, ID_FOCUS };

/* Radio entries take no shortcut marks: Zune shows "_" as text there. */
static const char *pages_labels[] = { "All", "Current page", "Range", NULL };
static const char *orient_labels[] = { "Portrait", "Landscape", NULL };
static const char *printers[] = { "Office laser", "Photo printer", "PDF file", NULL };
static const char *papers[] = { "A4", "Letter", "Legal", "A5", NULL };
static const char *papers_many[] = {
    "A3", "A4", "A5", "A6", "B4", "B5", "Letter", "Legal", "Executive",
    "Tabloid", "Envelope DL", "Envelope C5", "Envelope C6", "Index card", "Photo 10x15", NULL
};
/* Cycle entries carry no shortcut marks; the label beside them does. */
static const char *pages_cycle[] = { "All", "Current page", "Range", NULL };
static const char *orient_cycle[] = { "Portrait", "Landscape", NULL };

static Object *app, *win, *o_pages, *o_orient, *s_range, *c_printer, *c_paper;
static Object *b_print, *b_cancel;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static LONG active(Object *o, BOOL cycle)
{
    IPTR v = 0;
    get(o, cycle ? MUIA_Cycle_Active : MUIA_Radio_Active, &v);
    return (LONG)v;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL cycles = FALSE, many = FALSE;
    int k, running = 1, rc = 0;
    Object *pages_group, *orient_group;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "CYCLES"))
            cycles = TRUE;
        else if (!strcmp(argv[k], "MANY"))
            many = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    s_range = StringObject, StringFrame,
        MUIA_String_Contents, (IPTR)"1-3",
        MUIA_String_Accept, (IPTR)"0123456789-,",
        MUIA_CycleChain, 1,
    End;

    if (cycles) {
        /* The comparison variant: the same choices as cycles in the
           label column. */
        pages_group = ColGroup(2),
            Child, (IPTR)Label1("Pa_ges"),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(o_pages = MUI_MakeObject(MUIO_Cycle, (IPTR)"Pa_ges", (IPTR)pages_cycle)),
                Child, (IPTR)s_range,
            End),
            Child, (IPTR)Label1("_Orientation"),
            Child, (IPTR)(o_orient = MUI_MakeObject(MUIO_Cycle, (IPTR)"_Orientation", (IPTR)orient_cycle)),
        End;
        orient_group = HVSpace;
    } else {
        /* Radio buttons in a framed group whose title names the choice. */
        pages_group = VGroup, GroupFrameT("Pages"),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(o_pages = RadioObject,
                    MUIA_Radio_Entries, (IPTR)pages_labels,
                    MUIA_CycleChain, 1,
                End),
                Child, (IPTR)(VGroup,
                    Child, (IPTR)VSpace(0),
                    Child, (IPTR)s_range,
                End),
            End),
        End;
        orient_group = VGroup, GroupFrameT("Orientation"),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(o_orient = RadioObject,
                    MUIA_Group_Horiz, TRUE,
                    MUIA_Radio_Entries, (IPTR)orient_labels,
                    MUIA_CycleChain, 1,
                End),
                Child, (IPTR)HSpace(0),
            End),
        End;
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Choices",
        MUIA_Application_Base, (IPTR)"ZUIGCHOICES",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Print",
            MUIA_Window_ID, MAKE_ID('Z', 'C', 'H', 'O'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label1("_Printer"),
                    Child, (IPTR)(c_printer = MUI_MakeObject(MUIO_Cycle, (IPTR)"_Printer", (IPTR)printers)),
                    Child, (IPTR)Label1("Paper si_ze"),
                    Child, (IPTR)(c_paper = MUI_MakeObject(MUIO_Cycle, (IPTR)"Paper si_ze",
                                                          (IPTR)(many ? papers_many : papers))),
                End),
                Child, (IPTR)pages_group,
                Child, (IPTR)orient_group,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_print = SimpleButton("Pr_int")),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_cancel = SimpleButton("_Cancel")),
                End),
            End),
        End),
    End;

    if (!app) {
        PutStr("could not create the application\n");
        rc = 20;
        goto out;
    }

    /* A4 is the usual paper in the long list too. */
    if (many)
        set(c_paper, MUIA_Cycle_Active, 1);
    set(s_range, MUIA_Disabled, TRUE);

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(o_pages, MUIM_Notify, cycles ? MUIA_Cycle_Active : MUIA_Radio_Active,
             MUIV_EveryTime, (IPTR)app, 2, MUIM_Application_ReturnID, ID_PAGES);
    DoMethod(o_orient, MUIM_Notify, cycles ? MUIA_Cycle_Active : MUIA_Radio_Active,
             MUIV_EveryTime, (IPTR)app, 2, MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(c_printer, MUIM_Notify, MUIA_Cycle_Active, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(c_paper, MUIM_Notify, MUIA_Cycle_Active, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(b_print, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_PRINT);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_PAGES:
            /* The range field belongs to the Range choice. */
            set(s_range, MUIA_Disabled, active(o_pages, cycles) != 2);
            /* fall through */
        case ID_CHANGE:
        case ID_PRINT:
        case ID_CANCEL: {
            static char line[120];
            const char *what = id == ID_PRINT ? "print" : id == ID_CANCEL ? "cancel" : "change";
            snprintf(line, sizeof(line), "%s: printer %ld paper %ld pages %ld orientation %ld",
                     what, (long)active(c_printer, TRUE), (long)active(c_paper, TRUE),
                     (long)active(o_pages, cycles), (long)active(o_orient, cycles));
            logline(line);
            if (id == ID_PRINT || id == ID_CANCEL)
                running = 0;
            break;
        }
        case ID_FOCUS: {
            static char line[40];
            Object *a = NULL;
            const char *n = "none";
            get(win, MUIA_Window_ActiveObject, &a);
            if (a == c_printer) n = "printer";
            else if (a == c_paper) n = "paper";
            else if (a == o_pages) n = "pages";
            else if (a == s_range) n = "range";
            else if (a == o_orient) n = "orientation";
            else if (a == b_print) n = "Print";
            else if (a == b_cancel) n = "Cancel";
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

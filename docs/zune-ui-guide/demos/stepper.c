/*
    Demonstration for the Zune UI Guide page "Number choice", the part on
    the stepper (Stepper.mcc).

    A "Print" window:

    - Copies: a stepper from 1 to 99;
    - Scale: a stepper from 25 to 400, with the unit beside it;
    - Left margin: a stepper from -20 to 20 millimetres;
    - Print and Cancel.

    Nothing is printed: Print only reports the values.

    Usage: stepper [DISABLED] [LOG <file>]
      DISABLED  start with Scale unavailable
      LOG       appends a line for every change, change of focus and action

    Needs Stepper.mcc (mainline AROS).
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <zune/stepper.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum { ID_PRINT = 1, ID_CANCEL, ID_CHANGE, ID_FOCUS };

static Object *app, *win, *st_copies, *st_scale, *st_margin, *b_print, *b_cancel;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static LONG value(Object *o)
{
    IPTR v = 0;
    get(o, MUIA_Numeric_Value, &v);
    return (LONG)v;
}

static Object *stepper(LONG min, LONG max, LONG val)
{
    return StepperObject,
        MUIA_Numeric_Min, min,
        MUIA_Numeric_Max, max,
        MUIA_Numeric_Value, val,
        MUIA_Numeric_Default, val,
        MUIA_CycleChain, 1,
    End;
}

/* A row: the stepper, an optional unit, then room. */
static Object *row(Object *st, const char *unit)
{
    return HGroup,
        Child, (IPTR)st,
        Child, (IPTR)LLabel2(unit),
        Child, (IPTR)HSpace(0),
    End;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL disabled = FALSE;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "DISABLED"))
            disabled = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    st_copies = stepper(1, 99, 1);
    st_scale = stepper(25, 400, 100);
    st_margin = stepper(-20, 20, 0);
    if (!st_copies || !st_scale || !st_margin) {
        PutStr("could not create a stepper: is Stepper.mcc installed?\n");
        if (st_copies) MUI_DisposeObject(st_copies);
        if (st_scale) MUI_DisposeObject(st_scale);
        if (st_margin) MUI_DisposeObject(st_margin);
        rc = 20;
        goto out;
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Stepper",
        MUIA_Application_Base, (IPTR)"ZUIGSTEPPER",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Print",
            MUIA_Window_ID, MAKE_ID('Z', 'S', 'T', 'P'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label2("Copies"),
                    Child, (IPTR)row(st_copies, ""),
                    Child, (IPTR)Label2("Scale"),
                    Child, (IPTR)row(st_scale, "%"),
                    Child, (IPTR)Label2("Left margin"),
                    Child, (IPTR)row(st_margin, "mm"),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_print = SimpleButton("_Print")),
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

    if (disabled)
        set(st_scale, MUIA_Disabled, TRUE);

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(st_copies, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(st_scale, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(st_margin, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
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
        case ID_CHANGE:
        case ID_PRINT:
        case ID_CANCEL: {
            static char line[120];
            STRPTR typed = NULL;
            const char *what = id == ID_PRINT ? "print" : id == ID_CANCEL ? "cancel" : "change";
            /* The text in the field can differ from the value until the
               user presses Return or a step button. */
            get(st_copies, MUIA_String_Contents, &typed);
            snprintf(line, sizeof(line), "%s: copies %ld (field \"%s\") scale %ld margin %ld",
                     what, (long)value(st_copies), typed ? (char *)typed : "",
                     (long)value(st_scale), (long)value(st_margin));
            logline(line);
            if (id != ID_CHANGE)
                running = 0;
            break;
        }
        case ID_FOCUS: {
            static char line[40];
            Object *a = NULL;
            const char *n = "none";
            get(win, MUIA_Window_ActiveObject, &a);
            if (a == st_copies) n = "copies";
            else if (a == st_scale) n = "scale";
            else if (a == st_margin) n = "margin";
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

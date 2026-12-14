/*
    Demonstration for the Zune UI Guide page "Groups and layout", the part
    on Flexgroup with wrapping.

    A "Find pictures" window: a row of filter buttons that the user turns
    on and off. The row is a Flexgroup with MUIA_Flexgroup_Wrap: when the
    window gets narrower, the buttons that no longer fit move to the next
    line.

    Nothing is searched: the text under the buttons counts the filters.

    Usage: flexwrap [NOWRAP] [CENTER] [LOG <file>]
      NOWRAP  the same row without wrapping
      CENTER  each line centred instead of starting at the left
      LOG     appends a line for every change

    Needs Flexgroup.mcc with wrapping (mainline AROS).
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <zune/flexgroup.h>
#include <clib/alib_protos.h>

#ifndef MUIA_Flexgroup_Wrap
#define MUIA_Flexgroup_Wrap (MUIB_Flexgroup | 0x00000004)
#endif

struct Library *MUIMasterBase;

enum { ID_CLOSE = 1, ID_CHANGE };

#define FILTERS 9

static const char *names[FILTERS] = {
    "Landscape", "Portrait", "Black and white", "This year", "Edited",
    "With a caption", "Large", "PNG", "Not yet printed" };
static Object *app, *win, *flex, *b_filter[FILTERS], *t_count, *b_close;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* A toggle button that keeps its natural width (weight 0). */
static Object *filter(const char *text)
{
    return TextObject, ButtonFrame,
        MUIA_Background, MUII_ButtonBack,
        MUIA_Font, MUIV_Font_Button,
        MUIA_Text_Contents, (IPTR)text,
        MUIA_Text_PreParse, (IPTR)"\33c",
        MUIA_InputMode, MUIV_InputMode_Toggle,
        MUIA_HorizWeight, 0,
        MUIA_CycleChain, 1,
    End;
}

static void show_count(void)
{
    static char line[60];
    int k, n = 0;

    for (k = 0; k < FILTERS; k++) {
        IPTR sel = 0;
        get(b_filter[k], MUIA_Selected, &sel);
        if (sel)
            n++;
    }
    if (n == 0)
        strcpy(line, "No filter: all pictures.");
    else
        snprintf(line, sizeof(line), "%d filter%s chosen.", n, n == 1 ? "" : "s");
    set(t_count, MUIA_Text_Contents, (IPTR)line);
    logline(line);
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL wrap = TRUE, center = FALSE;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "NOWRAP"))
            wrap = FALSE;
        else if (!strcmp(argv[k], "CENTER"))
            center = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    flex = FlexgroupObject,
        MUIA_Flexgroup_Direction, MUIV_Flexgroup_Direction_Row,
        MUIA_Flexgroup_Wrap, wrap,
        MUIA_Flexgroup_Gap, 4,
        MUIA_Flexgroup_Justify,
            center ? MUIV_Flexgroup_Justify_Center : MUIV_Flexgroup_Justify_Start,
        MUIA_Flexgroup_Align, MUIV_Flexgroup_Align_Start,
    End;
    if (!flex) {
        PutStr("could not create the group: is Flexgroup.mcc installed?\n");
        rc = 20;
        goto out;
    }
    for (k = 0; k < FILTERS; k++) {
        b_filter[k] = filter(names[k]);
        if (b_filter[k])
            DoMethod(flex, OM_ADDMEMBER, (IPTR)b_filter[k]);
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Flexwrap",
        MUIA_Application_Base, (IPTR)"ZUIGFLEXWRAP",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Find pictures",
            MUIA_Window_ID, MAKE_ID('Z', 'F', 'L', 'X'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)LLabel("Show only"),
                Child, (IPTR)flex,
                Child, (IPTR)(t_count = TextObject,
                    MUIA_Text_Contents, (IPTR)"No filter: all pictures.",
                    MUIA_Text_SetMin, FALSE,
                End),
                Child, (IPTR)VSpace(0),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_close = SimpleButton("_Close")),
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
             MUIM_Application_ReturnID, ID_CLOSE);
    DoMethod(b_close, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);
    for (k = 0; k < FILTERS; k++)
        if (b_filter[k])
            DoMethod(b_filter[k], MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
                     MUIM_Application_ReturnID, ID_CHANGE);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_CHANGE:
            show_count();
            break;
        case ID_CLOSE:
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

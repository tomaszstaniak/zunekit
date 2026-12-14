/*
    Demonstration for the Zune UI Guide page "Multi-line text".

    A "What's new" window: release notes in a Floattext inside a
    Listview, wrapped to the width of the window, and a Close button.

    Usage: floattext [JUSTIFY] [INPUT] [NOLISTVIEW] [LOG <file>]
      JUSTIFY     lines filled to both edges
      INPUT       the lines can be selected like list entries
      NOLISTVIEW  the Floattext on its own, without a Listview
      LOG      appends a line for every action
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

enum { ID_CLOSE = 1 };

/* Paragraphs end with "\n"; an empty line separates them. Style codes
   hold until the end of their paragraph. */
static const char notes[] =
    "\33bVersion 1.2\33n\n"
    "\n"
    "Pictures open faster: the viewer reads only the part of a large "
    "picture that fits in the window, and the rest when you scroll.\n"
    "\n"
    "The slide show can now run in a window as well as on its own screen. "
    "Choose Window or Screen in the Display settings.\n"
    "\n"
    "\33bFixed\33n\n"
    "\n"
    "Pictures with a transparent background were shown on black. They are "
    "now shown on the background colour chosen in the settings.\n"
    "\n"
    "Renaming a picture to a name that already exists asks before it "
    "replaces the other file.\n";

static Object *app, *win, *ft, *b_close;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL justify = FALSE, input = FALSE, nolistview = FALSE;
    Object *view;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "JUSTIFY"))
            justify = TRUE;
        else if (!strcmp(argv[k], "INPUT"))
            input = TRUE;
        else if (!strcmp(argv[k], "NOLISTVIEW"))
            nolistview = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    ft = FloattextObject,
        ReadListFrame,
        MUIA_Background, MUII_ReadListBack,
        MUIA_Floattext_Text, (IPTR)notes,
        MUIA_Floattext_Justify, justify,
    End;
    if (nolistview)
        view = ft;
    else
        view = ListviewObject,
            MUIA_Listview_Input, input,
            MUIA_CycleChain, 1,
            MUIA_Listview_List, (IPTR)ft,
        End;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Floattext",
        MUIA_Application_Base, (IPTR)"ZUIGFLOAT",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"What's new in Viewer",
            MUIA_Window_ID, MAKE_ID('Z', 'F', 'L', 'T'),
            /* Text has no natural size: give the window one. */
            MUIA_Window_Width, MUIV_Window_Width_Visible(45),
            MUIA_Window_Height, MUIV_Window_Height_Visible(50),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)view,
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

    set(b_close, MUIA_CycleChain, 1);
    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);
    DoMethod(b_close, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_CLOSE:
        case MUIV_Application_ReturnID_Quit:
            logline("close");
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

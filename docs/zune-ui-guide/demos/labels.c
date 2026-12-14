/*
    Demonstration for the Zune UI Guide page "Label and static text".

    An "Information" window for a picture file:

    - the file name as a heading, in bold;
    - labels in a column, right-aligned, beside read-only values in a
      text frame and beside editable text fields;
    - a status line whose text changes;
    - Save and Cancel.

    Nothing is changed on disk: Save only reports the fields.

    Usage: labels [LEFT] [PLAIN] [NOFRAME] [LONG] [ELIDE] [LOG <file>]
      LEFT     labels aligned to the left
      PLAIN    labels without frame compensation (Label instead of Label2)
      NOFRAME  read-only values without a text frame
      LONG     a long location, wider than the window
      ELIDE    text that does not fit ends in "..." (the location loses its
               middle); needs a Zune with MUIA_Text_Shorten
      LOG      appends a line for every change and action
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <clib/alib_protos.h>

/* Older headers do not have MUI 5's MUIA_Text_Shorten; a Zune without it
   ignores the tag. */
#ifndef MUIA_Text_Shorten
#define MUIA_Text_Shorten             0x80428bbd
#define MUIV_Text_Shorten_ElideCenter 4
#define MUIV_Text_Shorten_ElideRight  5
#endif

struct Library *MUIMasterBase;

enum { ID_SAVE = 1, ID_CANCEL, ID_CHANGE };

static Object *app, *win, *s_name, *s_comment, *t_status, *b_save, *b_cancel;
static BPTR logfh;
static BOOL left, plain, noframe, elide;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* The label for a row: right-aligned by default, with the height of the
   framed object beside it. */
static Object *label(const char *text, BOOL framed_string)
{
    if (plain)
        return left ? LLabel(text) : Label(text);
    if (framed_string)
        return left ? LLabel2(text) : Label2(text);
    return left ? LLabel1(text) : Label1(text);
}

/* A read-only value: text in a text frame, or plain text. */
static Object *value(const char *text, LONG shorten)
{
    if (noframe)
        return TextObject,
            MUIA_Text_Contents, (IPTR)text,
            MUIA_Text_SetMin, FALSE,
            elide ? MUIA_Text_Shorten : TAG_IGNORE, shorten,
        End;
    return TextObject, TextFrame,
        MUIA_Background, MUII_TextBack,
        MUIA_Text_Contents, (IPTR)text,
        MUIA_Text_SetMin, FALSE,
        elide ? MUIA_Text_Shorten : TAG_IGNORE, shorten,
    End;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL longpath = FALSE;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "LEFT"))
            left = TRUE;
        else if (!strcmp(argv[k], "PLAIN"))
            plain = TRUE;
        else if (!strcmp(argv[k], "NOFRAME"))
            noframe = TRUE;
        else if (!strcmp(argv[k], "LONG"))
            longpath = TRUE;
        else if (!strcmp(argv[k], "ELIDE"))
            elide = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Labels",
        MUIA_Application_Base, (IPTR)"ZUIGLABELS",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Information",
            MUIA_Window_ID, MAKE_ID('Z', 'L', 'A', 'B'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(TextObject,
                    MUIA_Text_Contents, (IPTR)"\33bSunset.png",
                End),
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)label("Name", TRUE),
                    Child, (IPTR)(s_name = StringObject, StringFrame,
                        MUIA_String_Contents, (IPTR)"Sunset.png",
                        MUIA_CycleChain, 1,
                    End),
                    Child, (IPTR)label("Type", FALSE),
                    Child, (IPTR)value("PNG picture, 1280 x 800", MUIV_Text_Shorten_ElideRight),
                    Child, (IPTR)label("Size", FALSE),
                    Child, (IPTR)value("1 254 016 bytes", MUIV_Text_Shorten_ElideRight),
                    Child, (IPTR)label("Changed", FALSE),
                    Child, (IPTR)value("17-Nov-26 08:40", MUIV_Text_Shorten_ElideRight),
                    Child, (IPTR)label("Location", FALSE),
                    Child, (IPTR)value(longpath
                        ? "Work:Pictures/Holidays/2026/Coast/Evening walks/Selected for printing"
                        : "Work:Pictures", MUIV_Text_Shorten_ElideCenter),
                    Child, (IPTR)label("Comment", TRUE),
                    Child, (IPTR)(s_comment = StringObject, StringFrame,
                        MUIA_String_Contents, (IPTR)"",
                        MUIA_CycleChain, 1,
                    End),
                End),
                Child, (IPTR)(t_status = TextObject,
                    MUIA_Text_Contents, (IPTR)"No changes.",
                    MUIA_Text_SetMin, FALSE,
                    elide ? MUIA_Text_Shorten : TAG_IGNORE, MUIV_Text_Shorten_ElideRight,
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_save = SimpleButton("_Save")),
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

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(b_save, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(s_name, MUIM_Notify, MUIA_String_Contents, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(s_comment, MUIM_Notify, MUIA_String_Contents, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_CHANGE:
            /* The status line is as wide as the window: a longer text
               is cut, the window does not grow. */
            set(t_status, MUIA_Text_Contents,
                (IPTR)"Changed. Press Save to rename the file and store the comment.");
            logline("change");
            break;
        case ID_SAVE:
        case ID_CANCEL: {
            static char line[200];
            char *n = NULL, *c = NULL;
            get(s_name, MUIA_String_Contents, &n);
            get(s_comment, MUIA_String_Contents, &c);
            snprintf(line, sizeof(line), "%s: name '%s' comment '%s'",
                     id == ID_SAVE ? "save" : "cancel", n ? n : "", c ? c : "");
            logline(line);
            running = 0;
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

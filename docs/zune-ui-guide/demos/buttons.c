/*
    Demonstration for the Zune UI Guide page "Button".

    A "Text style" window, as a word processor shows it for the selected
    text:

    - Bold, Italic and Underline are toggle buttons: each stays pressed
      while its style is on.
    - "-" and "+" change the size. They repeat while held down, and their
      help bubbles say what they do.
    - Apply, Reset and Cancel are action buttons. Reset is available only
      after a change.

    The sample line shows the chosen style. Nothing is applied to a real
    document: Apply only reports the style.

    Usage: buttons [WIDE] [LOG <file>]
      WIDE   open the window wider than it needs to be
      LOG    appends a line for every press and every change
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

enum { ID_APPLY = 1, ID_RESET, ID_CANCEL, ID_STYLE, ID_SMALLER, ID_LARGER, ID_FOCUS };

#define SIZE_MIN 6
#define SIZE_MAX 72
#define SIZE_START 12

static Object *app, *win, *tb_bold, *tb_italic, *tb_under;
static Object *b_smaller, *b_larger, *t_size, *t_sample;
static Object *b_apply, *b_reset, *b_cancel;
static LONG size = SIZE_START;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* A toggle button: a text button that stays pressed while it is on. */
static Object *toggle_button(const char *label, char key)
{
    return TextObject,
        ButtonFrame,
        MUIA_Font, MUIV_Font_Button,
        MUIA_Background, MUII_ButtonBack,
        MUIA_Text_Contents, (IPTR)label,
        MUIA_Text_PreParse, (IPTR)"\33c",
        MUIA_Text_HiCharIdx, '_',
        MUIA_ControlChar, key,
        MUIA_InputMode, MUIV_InputMode_Toggle,
        MUIA_CycleChain, 1,
    End;
}

/* A small button whose label is a single sign: it keeps its width and
   explains itself in a help bubble. */
static Object *sign_button(const char *sign, const char *help)
{
    Object *o = SimpleButton(sign);
    if (o)
        SetAttrs(o, MUIA_HorizWeight, 0, MUIA_ShortHelp, (IPTR)help, TAG_DONE);
    return o;
}

static IPTR is_on(Object *o)
{
    IPTR v = FALSE;
    get(o, MUIA_Selected, &v);
    return v;
}

static void show(void)
{
    static char line[200], num[16];
    IPTR b = is_on(tb_bold), i = is_on(tb_italic), u = is_on(tb_under);

    snprintf(num, sizeof(num), "%ld pt", (long)size);
    set(t_size, MUIA_Text_Contents, (IPTR)num);
    snprintf(line, sizeof(line), "\33c%s%s%sThe quick brown fox",
             b ? "\33b" : "", i ? "\33i" : "", u ? "\33u" : "");
    set(t_sample, MUIA_Text_Contents, (IPTR)line);

    /* Reset is useful only when something differs from the start. */
    set(b_reset, MUIA_Disabled, !(b || i || u || size != SIZE_START));
    set(b_smaller, MUIA_Disabled, size <= SIZE_MIN);
    set(b_larger, MUIA_Disabled, size >= SIZE_MAX);
}

static void report(const char *what)
{
    static char line[120];
    snprintf(line, sizeof(line), "%s: bold %d italic %d underline %d size %ld", what,
             (int)is_on(tb_bold), (int)is_on(tb_italic), (int)is_on(tb_under), (long)size);
    logline(line);
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL wide = FALSE;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "WIDE"))
            wide = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Buttons",
        MUIA_Application_Base, (IPTR)"ZUIGBUTTONS",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Text style",
            MUIA_Window_ID, MAKE_ID('Z', 'B', 'T', 'N'),
            wide ? MUIA_Window_Width : TAG_IGNORE, MUIV_Window_Width_Visible(60),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(t_sample = TextObject, TextFrame,
                    MUIA_Background, MUII_TextBack,
                    MUIA_Text_Contents, (IPTR)"",
                    MUIA_Text_SetVMax, FALSE,
                End),

                Child, (IPTR)(HGroup,
                    Child, (IPTR)(HGroup, MUIA_Group_SameWidth, TRUE,
                        Child, (IPTR)(tb_bold = toggle_button("_Bold", 'b')),
                        Child, (IPTR)(tb_italic = toggle_button("_Italic", 'i')),
                        Child, (IPTR)(tb_under = toggle_button("_Underline", 'u')),
                    End),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)Label1("Size"),
                    Child, (IPTR)(b_smaller = sign_button("-", "Smaller text")),
                    Child, (IPTR)(t_size = TextObject, TextFrame,
                        MUIA_Background, MUII_TextBack,
                        MUIA_Text_PreParse, (IPTR)"\33r",
                        MUIA_FixWidthTxt, (IPTR)"000 pt",
                    End),
                    Child, (IPTR)(b_larger = sign_button("+", "Larger text")),
                End),

                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_apply = SimpleButton("_Apply")),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_reset = SimpleButton("_Reset")),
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
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);

    /* Toggle buttons: react to MUIA_Selected, which changes on every
       press, from the mouse, the keyboard or the program. */
    DoMethod(tb_bold, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_STYLE);
    DoMethod(tb_italic, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_STYLE);
    DoMethod(tb_under, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_STYLE);

    /* Repeating buttons: MUIA_Timer counts up once at the press and then
       again while the button is held down. */
    DoMethod(b_smaller, MUIM_Notify, MUIA_Timer, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SMALLER);
    DoMethod(b_larger, MUIM_Notify, MUIA_Timer, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_LARGER);

    /* Action buttons: act when the button is released over it
       (MUIA_Pressed becomes FALSE). */
    DoMethod(b_apply, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_APPLY);
    DoMethod(b_reset, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_RESET);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);

    set(b_smaller, MUIA_CycleChain, 1);
    set(b_larger, MUIA_CycleChain, 1);
    show();
    set(win, MUIA_Window_Open, TRUE);
    set(win, MUIA_Window_ActiveObject, (IPTR)tb_bold);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_STYLE:
            show();
            report("style");
            break;
        case ID_SMALLER:
        case ID_LARGER: {
            IPTR t = 0;
            get(id == ID_SMALLER ? b_smaller : b_larger, MUIA_Timer, &t);
            if (t == 0)         /* reset at the next press, not a step */
                break;
            if (id == ID_SMALLER && size > SIZE_MIN)
                size--;
            else if (id == ID_LARGER && size < SIZE_MAX)
                size++;
            show();
            report(id == ID_SMALLER ? "smaller" : "larger");
            break;
        }
        case ID_RESET:
            nnset(tb_bold, MUIA_Selected, FALSE);
            nnset(tb_italic, MUIA_Selected, FALSE);
            nnset(tb_under, MUIA_Selected, FALSE);
            size = SIZE_START;
            show();
            report("reset");
            /* Reset is now disabled; give the focus to a usable object. */
            set(win, MUIA_Window_ActiveObject, (IPTR)tb_bold);
            break;
        case ID_APPLY:
            report("apply");
            running = 0;
            break;
        case ID_CANCEL:
            report("cancel");
            running = 0;
            break;
        case ID_FOCUS: {
            static char line[40];
            Object *a = NULL;
            const char *n = "none";
            get(win, MUIA_Window_ActiveObject, &a);
            if (a == tb_bold) n = "Bold";
            else if (a == tb_italic) n = "Italic";
            else if (a == tb_under) n = "Underline";
            else if (a == b_smaller) n = "-";
            else if (a == b_larger) n = "+";
            else if (a == b_apply) n = "Apply";
            else if (a == b_reset) n = "Reset";
            else if (a == b_cancel) n = "Cancel";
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

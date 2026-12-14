/*
    Demonstration for the Zune UI Guide page "Checkbox".

    A "Saving" settings window, as a text editor shows it:

    - "Make a backup copy" with a dependent option below it, "Keep all
      older copies", which is unavailable while the first one is off;
    - two independent options;
    - Save, Use and Cancel at the lower right, as in AROS's preferences
      windows. A checkbox changes nothing on its own: the settings take
      effect with Save or Use.

    Nothing is saved: Save and Use only report the settings.

    Usage: checkbox [LEFT] [NOCHAIN] [LONG] [LOG <file>]
      LEFT     the option texts in a label column on the left of the
               checkboxes, instead of on their right
      NOCHAIN  leave the checkboxes out of the Tab order (as
               MUI_MakeObject(MUIO_Checkmark) creates them)
      LONG     long option texts
      LOG      appends a line for every change, focus change and action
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

enum { ID_SAVE = 1, ID_USE, ID_CANCEL, ID_BACKUP, ID_CHANGE, ID_FOCUS };

static Object *app, *win, *cb_backup, *cb_keep, *cb_auto, *cb_trim;
static Object *t_keep, *b_save, *b_use, *b_cancel;
static BOOL left, nochain;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static IPTR is_on(Object *o)
{
    IPTR v = FALSE;
    get(o, MUIA_Selected, &v);
    return v;
}

static void report(const char *what)
{
    static char line[120];
    snprintf(line, sizeof(line), "%s: backup %d keep %d auto %d trim %d", what,
             (int)is_on(cb_backup), (int)is_on(cb_keep), (int)is_on(cb_auto),
             (int)is_on(cb_trim));
    logline(line);
}

/* A checkbox with its text on the right, the usual Zune layout. The
   label passed to MUI_MakeObject only gives the checkbox its shortcut
   letter; the visible text is a separate label object. */
static Object *option_right(Object **cb, Object **text, const char *label, BOOL on)
{
    Object *t;
    *cb = MUI_MakeObject(MUIO_Checkmark, (IPTR)label);
    if (*cb)
        set(*cb, MUIA_Selected, on);
    t = LLabel1(label);
    if (text)
        *text = t;
    return HGroup,
        Child, (IPTR)*cb,
        Child, (IPTR)t,
        Child, (IPTR)HSpace(0),
    End;
}

/* Indentation for a dependent option: about the width of a checkbox and
   the space after it, in the window's font. */
static Object *indent(void)
{
    return RectangleObject, MUIA_FixWidthTxt, (IPTR)"MMM", End;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL longtext = FALSE;
    int k, running = 1, rc = 0;
    const char *l_backup, *l_keep, *l_auto, *l_trim;
    Object *options;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "LEFT"))
            left = TRUE;
        else if (!strcmp(argv[k], "NOCHAIN"))
            nochain = TRUE;
        else if (!strcmp(argv[k], "LONG"))
            longtext = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (longtext) {
        l_backup = "Make a _backup copy of the previous version when saving";
        l_keep = "_Keep all older copies instead of only the last one";
        l_auto = "Save _automatically every ten minutes while editing";
        l_trim = "_Remove spaces and tabs at the ends of lines when saving";
    } else {
        l_backup = "Make a _backup copy";
        l_keep = "_Keep all older copies";
        l_auto = "Save _automatically";
        l_trim = "_Remove spaces at line ends";
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    if (left) {
        /* The variant for comparison: texts in a right-aligned label
           column, checkboxes in the column beside it. */
        options = ColGroup(2),
            Child, (IPTR)Label1(l_backup),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(cb_backup = MUI_MakeObject(MUIO_Checkmark, (IPTR)l_backup)),
                Child, (IPTR)HSpace(0),
            End),
            Child, (IPTR)(t_keep = Label1(l_keep)),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(cb_keep = MUI_MakeObject(MUIO_Checkmark, (IPTR)l_keep)),
                Child, (IPTR)HSpace(0),
            End),
            Child, (IPTR)Label1(l_auto),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(cb_auto = MUI_MakeObject(MUIO_Checkmark, (IPTR)l_auto)),
                Child, (IPTR)HSpace(0),
            End),
            Child, (IPTR)Label1(l_trim),
            Child, (IPTR)(HGroup,
                Child, (IPTR)(cb_trim = MUI_MakeObject(MUIO_Checkmark, (IPTR)l_trim)),
                Child, (IPTR)HSpace(0),
            End),
        End;
        if (cb_backup)
            set(cb_backup, MUIA_Selected, TRUE);
    } else {
        options = VGroup,
            Child, (IPTR)option_right(&cb_backup, NULL, l_backup, TRUE),
            Child, (IPTR)(HGroup,
                Child, (IPTR)indent(),
                Child, (IPTR)option_right(&cb_keep, &t_keep, l_keep, FALSE),
            End),
            Child, (IPTR)option_right(&cb_auto, NULL, l_auto, FALSE),
            Child, (IPTR)option_right(&cb_trim, NULL, l_trim, TRUE),
        End;
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Checkbox",
        MUIA_Application_Base, (IPTR)"ZUIGCHECKBOX",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Saving",
            MUIA_Window_ID, MAKE_ID('Z', 'C', 'H', 'K'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(VGroup, GroupFrameT("When a document is saved"),
                    Child, (IPTR)options,
                End),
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

    /* MUI_MakeObject(MUIO_Checkmark) does not put the checkbox in the Tab
       order, unlike MUIO_Button. Add it, unless NOCHAIN shows the default. */
    if (!nochain) {
        set(cb_backup, MUIA_CycleChain, 1);
        set(cb_keep, MUIA_CycleChain, 1);
        set(cb_auto, MUIA_CycleChain, 1);
        set(cb_trim, MUIA_CycleChain, 1);
    }

    /* The dependent option is unavailable while its condition is off;
       its text fades with it when it is a disabled label. */
    set(cb_keep, MUIA_Disabled, !is_on(cb_backup));
    set(t_keep, MUIA_Disabled, !is_on(cb_backup));

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(cb_backup, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_BACKUP);
    DoMethod(cb_keep, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(cb_auto, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(cb_trim, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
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
        case ID_BACKUP:
            set(cb_keep, MUIA_Disabled, !is_on(cb_backup));
            set(t_keep, MUIA_Disabled, !is_on(cb_backup));
            report("change");
            break;
        case ID_CHANGE:
            report("change");
            break;
        case ID_SAVE:
            report("save");
            running = 0;
            break;
        case ID_USE:
            report("use");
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
            if (a == cb_backup) n = "backup";
            else if (a == cb_keep) n = "keep";
            else if (a == cb_auto) n = "auto";
            else if (a == cb_trim) n = "trim";
            else if (a == b_save) n = "Save";
            else if (a == b_use) n = "Use";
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

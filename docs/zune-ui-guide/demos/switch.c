/*
    Demonstration for the Zune UI Guide page "Switch" (SlideSwitch.mcc).

    A "Notifications" window:

    - Show notifications: a switch that turns the feature on and off at
      once;
    - Play a sound and Show on the lock screen: switches that are
      unavailable while notifications are off;
    - a line of text that says what the program does now.

    Nothing is shown or played: the text only reports the switches.

    Usage: switch [REVERSE] [LOG <file>]
      REVERSE  switches with On at the left (MUIA_Numeric_Reverse)
      LOG      appends a line for every change and change of focus

    Needs SlideSwitch.mcc (mainline AROS).
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <zune/slideswitch.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum { ID_CLOSE = 1, ID_CHANGE, ID_FOCUS };

static Object *app, *win, *sw_show, *sw_sound, *sw_lock, *t_state, *b_close;
static BPTR logfh;
static BOOL reverse;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static LONG is_on(Object *o)
{
    IPTR v = 0;
    get(o, MUIA_Numeric_Value, &v);
    return (LONG)v;
}

static Object *make_switch(LONG value)
{
    return MUI_NewObject(MUIC_SlideSwitch,
        MUIA_Numeric_Value, value,
        MUIA_Numeric_Default, value,
        MUIA_Numeric_Reverse, reverse,
        MUIA_CycleChain, 1,
        TAG_DONE);
}

/* A row: the switch, then room, so the switch keeps its own width. */
static Object *row(Object *sw)
{
    return HGroup,
        Child, (IPTR)sw,
        Child, (IPTR)HSpace(0),
    End;
}

static void show_state(void)
{
    static char line[100];
    LONG show = is_on(sw_show);

    /* The two other switches mean nothing while notifications are off. */
    set(sw_sound, MUIA_Disabled, !show);
    set(sw_lock, MUIA_Disabled, !show);

    if (!show)
        strcpy(line, "Notifications are off.");
    else
        snprintf(line, sizeof(line), "Notifications are shown%s%s.",
                 is_on(sw_sound) ? ", with a sound" : ", without a sound",
                 is_on(sw_lock) ? ", also on the lock screen" : "");
    set(t_state, MUIA_Text_Contents, (IPTR)line);
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "REVERSE"))
            reverse = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    sw_show = make_switch(MUIV_SlideSwitch_On);
    sw_sound = make_switch(MUIV_SlideSwitch_On);
    sw_lock = make_switch(MUIV_SlideSwitch_Off);
    if (!sw_show || !sw_sound || !sw_lock) {
        PutStr("could not create a switch: is SlideSwitch.mcc installed?\n");
        if (sw_show) MUI_DisposeObject(sw_show);
        if (sw_sound) MUI_DisposeObject(sw_sound);
        if (sw_lock) MUI_DisposeObject(sw_lock);
        rc = 20;
        goto out;
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Switch",
        MUIA_Application_Base, (IPTR)"ZUIGSWITCH",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Notifications",
            MUIA_Window_ID, MAKE_ID('Z', 'S', 'W', 'I'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label1("Show notifications"),
                    Child, (IPTR)row(sw_show),
                    Child, (IPTR)Label1("Play a sound"),
                    Child, (IPTR)row(sw_sound),
                    Child, (IPTR)Label1("Show on the lock screen"),
                    Child, (IPTR)row(sw_lock),
                End),
                Child, (IPTR)(t_state = TextObject,
                    MUIA_Text_Contents, (IPTR)"",
                    MUIA_FixWidthTxt,
                        (IPTR)"Notifications are shown, without a sound, also on the lock screen.",
                End),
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
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(sw_show, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(sw_sound, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(sw_lock, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(b_close, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);

    show_state();
    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_CHANGE: {
            static char line[80];
            show_state();
            snprintf(line, sizeof(line), "change: show %ld sound %ld lock %ld",
                     (long)is_on(sw_show), (long)is_on(sw_sound), (long)is_on(sw_lock));
            logline(line);
            break;
        }
        case ID_FOCUS: {
            static char line[40];
            Object *a = NULL;
            const char *n = "none";
            get(win, MUIA_Window_ActiveObject, &a);
            if (a == sw_show) n = "show";
            else if (a == sw_sound) n = "sound";
            else if (a == sw_lock) n = "lock";
            else if (a == b_close) n = "Close";
            else if (a) n = "other";
            snprintf(line, sizeof(line), "focus: %s", n);
            logline(line);
            break;
        }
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

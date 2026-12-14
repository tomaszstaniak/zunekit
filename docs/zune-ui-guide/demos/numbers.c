/*
    Demonstration for the Zune UI Guide page "Number choice".

    A "Playback" window, as a music player shows it:

    - Volume: a slider from 0 to 100 %;
    - Balance: a slider from left to right whose middle is 0, with text
      that says which side is louder;
    - Repeat: a numeric button from 1 to 10 times;
    - Speed: a knob from 50 to 200 %;
    - Fade-out: a number typed into a field that accepts only digits.

    Nothing is played: Use only reports the values.

    Usage: numbers [DISABLED] [LOG <file>]
      DISABLED  start with the balance and speed controls unavailable
      LOG       appends a line for every change, focus change and action
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/utility.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum { ID_USE = 1, ID_CANCEL, ID_CHANGE, ID_FOCUS };

static Object *app, *win, *sl_volume, *sl_balance, *nb_repeat, *kn_speed, *s_fade;
static Object *b_use, *b_cancel, *t_speed;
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

/* The balance slider shows words instead of a signed number: a subclass
   of Slider answers MUIM_Numeric_Stringify. */
static struct MUI_CustomClass *balance_class;

static IPTR balance_stringify(struct IClass *cl, Object *obj, struct MUIP_Numeric_Stringify *msg)
{
    static char buf[32];
    LONG v = msg->value;
    if (v == 0)
        strcpy(buf, "Centre");
    else
        snprintf(buf, sizeof(buf), "%ld %s", (long)(v < 0 ? -v : v), v < 0 ? "left" : "right");
    return (IPTR)buf;
}

BOOPSI_DISPATCHER(IPTR, balance_dispatcher, cl, obj, msg)
{
    if (msg->MethodID == MUIM_Numeric_Stringify)
        return balance_stringify(cl, obj, (struct MUIP_Numeric_Stringify *)msg);
    return DoSuperMethodA(cl, obj, msg);
}
BOOPSI_DISPATCHER_END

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

    balance_class = MUI_CreateCustomClass(NULL, MUIC_Slider, NULL, 0, balance_dispatcher);
    if (!balance_class) {
        rc = 20;
        goto out;
    }

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Numbers",
        MUIA_Application_Base, (IPTR)"ZUIGNUMBERS",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Playback",
            MUIA_Window_ID, MAKE_ID('Z', 'N', 'U', 'M'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label1("_Volume"),
                    Child, (IPTR)(sl_volume = SliderObject,
                        MUIA_Numeric_Min, 0,
                        MUIA_Numeric_Max, 100,
                        MUIA_Numeric_Value, 80,
                        MUIA_Numeric_Default, 80,
                        MUIA_Numeric_Format, (IPTR)"%ld %%",
                        MUIA_ControlChar, 'v',
                        MUIA_CycleChain, 1,
                    End),

                    Child, (IPTR)Label1("_Balance"),
                    Child, (IPTR)(sl_balance = NewObject(balance_class->mcc_Class, NULL,
                        MUIA_Numeric_Min, -10,
                        MUIA_Numeric_Max, 10,
                        MUIA_Numeric_Value, 0,
                        MUIA_Numeric_Default, 0,
                        MUIA_ControlChar, 'b',
                        MUIA_CycleChain, 1,
                        TAG_DONE)),

                    Child, (IPTR)Label1("_Repeat"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)(nb_repeat = MUI_MakeObject(MUIO_NumericButton,
                            (IPTR)"_Repeat", 1, 10, (IPTR)"%ld")),
                        Child, (IPTR)LLabel1("times"),
                        Child, (IPTR)HSpace(0),
                    End),

                    Child, (IPTR)Label1("_Speed"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)(kn_speed = KnobObject,
                            MUIA_Numeric_Min, 50,
                            MUIA_Numeric_Max, 200,
                            MUIA_Numeric_Value, 100,
                            MUIA_Numeric_Default, 100,
                            MUIA_Numeric_Format, (IPTR)"%ld %%",
                            MUIA_ControlChar, 's',
                            MUIA_CycleChain, 1,
                        End),
                        /* A knob shows no number: show it beside. */
                        Child, (IPTR)(t_speed = TextObject,
                            MUIA_Text_Contents, (IPTR)"100 %",
                            MUIA_FixWidthTxt, (IPTR)"000 %",
                        End),
                        Child, (IPTR)HSpace(0),
                    End),

                    Child, (IPTR)Label2("_Fade-out"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)(s_fade = StringObject, StringFrame,
                            MUIA_String_Accept, (IPTR)"0123456789",
                            MUIA_String_MaxLen, 4,
                            MUIA_String_Integer, 3,
                            MUIA_FixWidthTxt, (IPTR)"00000",
                            MUIA_ControlChar, 'f',
                            MUIA_CycleChain, 1,
                        End),
                        Child, (IPTR)LLabel2("seconds"),
                        Child, (IPTR)HSpace(0),
                    End),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(HGroup, MUIA_Group_SameWidth, TRUE,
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

    set(nb_repeat, MUIA_CycleChain, 1);
    if (disabled) {
        set(sl_balance, MUIA_Disabled, TRUE);
        set(kn_speed, MUIA_Disabled, TRUE);
    }

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    DoMethod(sl_volume, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(sl_balance, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(nb_repeat, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(kn_speed, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(s_fade, MUIM_Notify, MUIA_String_Acknowledge, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CHANGE);
    DoMethod(b_use, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_USE);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_CHANGE:
        case ID_USE:
        case ID_CANCEL: {
            static char line[120], speed[16];
            snprintf(speed, sizeof(speed), "%ld %%", (long)value(kn_speed));
            set(t_speed, MUIA_Text_Contents, (IPTR)speed);
            IPTR fade = 0;
            const char *what = id == ID_USE ? "use" : id == ID_CANCEL ? "cancel" : "change";
            get(s_fade, MUIA_String_Integer, &fade);
            snprintf(line, sizeof(line), "%s: volume %ld balance %ld repeat %ld speed %ld fade %ld",
                     what, (long)value(sl_volume), (long)value(sl_balance), (long)value(nb_repeat),
                     (long)value(kn_speed), (long)fade);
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
            if (a == sl_volume) n = "volume";
            else if (a == sl_balance) n = "balance";
            else if (a == nb_repeat) n = "repeat";
            else if (a == kn_speed) n = "speed";
            else if (a == s_fade) n = "fade";
            else if (a == b_use) n = "Use";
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
    if (balance_class)
        MUI_DeleteCustomClass(balance_class);
    CloseLibrary(MUIMasterBase);
    if (logfh)
        Close(logfh);
    return rc;
}

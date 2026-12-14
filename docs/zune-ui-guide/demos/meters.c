/*
    Demonstration for the Zune UI Guide pages "Level meter", "Status lamp",
    "Duration" and "Waveform".

    A "Recorder" window, as a sound recorder shows it:

    - a lamp and a line of text for the state: stopped, recording, too loud;
    - the recorded time;
    - a level meter for the left and for the right channel;
    - the recorded signal, with a marker the user sets by clicking in it;
    - Record and Stop.

    Nothing is recorded: the levels and the signal are made up.

    Usage: meters [NEEDLE] [VERTICAL] [FLAT] [STILL] [LAMPS] [LOG <file>]
      NEEDLE    needle meters instead of segments
      VERTICAL  vertical segment meters
      FLAT      a flat lamp instead of an LED
      STILL     a fixed picture of a recording: nothing moves
      LAMPS     also open a window with the lamp colours, sizes and styles
      LOG       appends a line for every action and every click in the signal

    Needs Lamp.mcc and Duration.mcc (mainline AROS). Without Waveform.mcc
    the window shows a line of text in its place.
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <zune/duration.h>
#include <clib/alib_protos.h>

/* Lamp.mcc: the installed header is <mui/Lamp_mcc.h>; the values used here
   are repeated so the demonstration builds without it. */
#define MUIC_Lamp               "Lamp.mcc"
#define MUIA_Lamp_Type          0x85b90001ul
#define MUIA_Lamp_Color         0x85b90002ul
#define MUIV_Lamp_Type_Tiny     0
#define MUIV_Lamp_Type_Huge     4
#define MUIV_Lamp_Color_Off     0
#define MUIV_Lamp_Color_Ok      1
#define MUIV_Lamp_Color_Error   3
#ifndef MUIB_AROS
#define MUIB_AROS               0x80000000
#endif
#define MUIA_Lamp_Style         (MUIB_AROS | 0x00000D01UL)
#define MUIA_Lamp_Diameter      (MUIB_AROS | 0x00000D02UL)
#define MUIA_Lamp_Intensity     (MUIB_AROS | 0x00000D03UL)
#define MUIV_Lamp_Style_Flat    0
#define MUIV_Lamp_Style_LED     1

/* Waveform.mcc: the same, for an SDK older than the class. */
#define MUIC_Waveform               "Waveform.mcc"
#define MUIA_Waveform_Position      (MUIB_AROS | 0x00000F01)
#define MUIA_Waveform_Selected      (MUIB_AROS | 0x00000F02)
#define MUIM_Waveform_SetSamples    (MUIB_AROS | 0x00000F03)
#define MUIV_Waveform_Position_None 0xffffffffUL

struct Library *MUIMasterBase;

enum { ID_CLOSE = 1, ID_RECORD, ID_STOP, ID_SELECT };

#define RATE      400               /* made-up samples per second */
#define TICKS     10                /* updates per second */
#define MAXSEC    120
#define LOUD      90                /* a level above this is too loud */

static Object *app, *win, *lampwin, *lamp, *t_state, *duration, *m_left, *m_right;
static Object *wave, *b_record, *b_stop;
static BPTR logfh;
static WORD samples[RATE * MAXSEC];
static ULONG count, ticks, seed = 12345;
static BOOL recording;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

static ULONG rnd(ULONG n)
{
    seed = seed * 1103515245 + 12345;
    return (seed >> 16) % n;
}

/* One update: a new level for each channel and the samples that go with
   the left one. */
static void tick(void)
{
    static LONG left = 40, right = 40;
    ULONG i, n = RATE / TICKS;

    left += (LONG)rnd(31) - 15;
    right += (LONG)rnd(31) - 15;
    if (left < 5) left = 5;
    if (left > 100) left = 100;
    if (right < 5) right = 5;
    if (right > 100) right = 100;

    for (i = 0; i < n && count < RATE * MAXSEC; i++, count++) {
        LONG a = left * 320;
        samples[count] = (WORD)((LONG)rnd(2 * a + 1) - a);
    }
    ticks++;

    set(m_left, MUIA_Numeric_Value, left);
    set(m_right, MUIA_Numeric_Value, right);
    set(duration, MUIA_Numeric_Value, ticks / TICKS);
    if (wave)
        DoMethod(wave, MUIM_Waveform_SetSamples, (IPTR)samples, count);

    if (left > LOUD || right > LOUD) {
        set(lamp, MUIA_Lamp_Color, MUIV_Lamp_Color_Error);
        set(t_state, MUIA_Text_Contents, (IPTR)"Too loud");
    } else {
        set(lamp, MUIA_Lamp_Color, MUIV_Lamp_Color_Ok);
        set(t_state, MUIA_Text_Contents, (IPTR)"Recording");
    }
}

static void stop(void)
{
    recording = FALSE;
    set(lamp, MUIA_Lamp_Color, MUIV_Lamp_Color_Off);
    set(t_state, MUIA_Text_Contents, (IPTR)"Stopped");
    set(m_left, MUIA_Numeric_Value, 0);
    set(m_right, MUIA_Numeric_Value, 0);
    set(b_record, MUIA_Disabled, FALSE);
    set(b_stop, MUIA_Disabled, TRUE);
}

static Object *meter(BOOL needle, BOOL vertical)
{
    if (needle)
        return LevelmeterObject,
            MUIA_Numeric_Min, 0,
            MUIA_Numeric_Max, 100,
        End;
    return LevelmeterObject,
        MUIA_Numeric_Min, 0,
        MUIA_Numeric_Max, 100,
        MUIA_Levelmeter_Style, MUIV_Levelmeter_Style_Segments,
        MUIA_Levelmeter_Horiz, !vertical,
        MUIA_Levelmeter_Segments, 20,
        MUIA_Levelmeter_WarningSegments, 4,     /* 70 to 90 */
        MUIA_Levelmeter_CriticalSegments, 2,    /* above 90 */
    End;
}

static Object *a_lamp(ULONG colour, ULONG type, ULONG style)
{
    return MUI_NewObject(MUIC_Lamp,
        MUIA_Lamp_Color, colour,
        MUIA_Lamp_Type, type,
        MUIA_Lamp_Style, style,
        TAG_DONE);
}

/* The second window: every predefined colour, flat and as an LED, and the
   five sizes. */
static Object *lamp_window(void)
{
    static const char *names[] = {
        "Off", "Ok", "Warning", "Error", "Fatal error", "Processing",
        "Looking up", "Connecting", "Sending data", "Receiving data",
        "Loading data", "Saving data" };
    Object *grid = ColGroup(6), End, *sizes = HGroup, End, *w;
    ULONG i;

    if (!grid || !sizes)
        return NULL;
    for (i = 0; i < 12; i++) {
        DoMethod(grid, OM_ADDMEMBER, (IPTR)a_lamp(i, 2, MUIV_Lamp_Style_Flat));
        DoMethod(grid, OM_ADDMEMBER, (IPTR)a_lamp(i, 2, MUIV_Lamp_Style_LED));
        DoMethod(grid, OM_ADDMEMBER, (IPTR)LLabel(names[i]));
    }
    DoMethod(sizes, OM_ADDMEMBER, (IPTR)Label("Sizes"));
    for (i = MUIV_Lamp_Type_Tiny; i <= MUIV_Lamp_Type_Huge; i++)
        DoMethod(sizes, OM_ADDMEMBER, (IPTR)a_lamp(MUIV_Lamp_Color_Ok, i, MUIV_Lamp_Style_Flat));
    for (i = MUIV_Lamp_Type_Tiny; i <= MUIV_Lamp_Type_Huge; i++)
        DoMethod(sizes, OM_ADDMEMBER, (IPTR)a_lamp(MUIV_Lamp_Color_Ok, i, MUIV_Lamp_Style_LED));
    /* An LED can have any diameter from 5 to 64 pixels. */
    for (i = 12; i <= 24; i += 6)
        DoMethod(sizes, OM_ADDMEMBER, (IPTR)MUI_NewObject(MUIC_Lamp,
            MUIA_Lamp_Color, MUIV_Lamp_Color_Ok,
            MUIA_Lamp_Style, MUIV_Lamp_Style_LED,
            MUIA_Lamp_Diameter, i,
            TAG_DONE));
    DoMethod(sizes, OM_ADDMEMBER, (IPTR)HSpace(0));

    w = WindowObject,
        MUIA_Window_Title, (IPTR)"Lamps",
        MUIA_Window_ID, MAKE_ID('Z', 'L', 'M', 'P'),
        WindowContents, (IPTR)(VGroup,
            Child, (IPTR)(TextObject,
                MUIA_Text_Contents, (IPTR)"Each colour: flat, then as an LED",
            End),
            Child, (IPTR)grid,
            Child, (IPTR)sizes,
        End),
    End;
    return w;
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    BOOL needle = FALSE, vertical = FALSE, flat = FALSE, still = FALSE, lamps = FALSE;
    Object *meters, *signal;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "NEEDLE")) needle = TRUE;
        else if (!strcmp(argv[k], "VERTICAL")) vertical = TRUE;
        else if (!strcmp(argv[k], "FLAT")) flat = TRUE;
        else if (!strcmp(argv[k], "STILL")) still = TRUE;
        else if (!strcmp(argv[k], "LAMPS")) lamps = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    m_left = meter(needle, vertical);
    m_right = meter(needle, vertical);
    if (needle || vertical)
        meters = HGroup,
            Child, (IPTR)HSpace(0),
            Child, (IPTR)(VGroup,
                Child, (IPTR)m_left,
                Child, (IPTR)CLabel("Left"),
            End),
            Child, (IPTR)(VGroup,
                Child, (IPTR)m_right,
                Child, (IPTR)CLabel("Right"),
            End),
            Child, (IPTR)HSpace(0),
        End;
    else
        meters = ColGroup(2),
            Child, (IPTR)Label("Left"),
            Child, (IPTR)m_left,
            Child, (IPTR)Label("Right"),
            Child, (IPTR)m_right,
        End;

    wave = MUI_NewObject(MUIC_Waveform, TextFrame, TAG_DONE);
    signal = wave ? wave : TextObject, TextFrame,
        MUIA_Text_Contents, (IPTR)"\33cWaveform.mcc is not installed",
    End;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Meters",
        MUIA_Application_Base, (IPTR)"ZUIGMETERS",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Recorder",
            MUIA_Window_ID, MAKE_ID('Z', 'M', 'E', 'T'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(lamp = MUI_NewObject(MUIC_Lamp,
                        MUIA_Lamp_Color, MUIV_Lamp_Color_Off,
                        MUIA_Lamp_Style, flat ? MUIV_Lamp_Style_Flat : MUIV_Lamp_Style_LED,
                        MUIA_Lamp_Diameter, 12,
                        TAG_DONE)),
                    Child, (IPTR)(t_state = TextObject,
                        MUIA_Text_Contents, (IPTR)"Stopped",
                        MUIA_FixWidthTxt, (IPTR)"Recording",
                    End),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(duration = MUI_NewObject(MUIC_Duration,
                        TextFrame,
                        MUIA_Background, MUII_TextBack,
                        MUIA_Numeric_Value, 0,
                        TAG_DONE)),
                End),
                Child, (IPTR)meters,
                Child, (IPTR)signal,
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_record = SimpleButton("_Record")),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(b_stop = SimpleButton("_Stop")),
                End),
            End),
        End),
    End;

    if (!app || !lamp || !duration) {
        PutStr("could not create the window: are Lamp.mcc and Duration.mcc installed?\n");
        rc = 20;
        goto out;
    }

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CLOSE);
    DoMethod(b_record, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_RECORD);
    DoMethod(b_stop, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_STOP);
    if (wave)
        DoMethod(wave, MUIM_Notify, MUIA_Waveform_Selected, MUIV_EveryTime, (IPTR)app, 2,
                 MUIM_Application_ReturnID, ID_SELECT);
    set(b_stop, MUIA_Disabled, TRUE);

    if (lamps && (lampwin = lamp_window())) {
        DoMethod(app, OM_ADDMEMBER, (IPTR)lampwin);
        DoMethod(lampwin, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)lampwin, 3,
                 MUIM_Set, MUIA_Window_Open, FALSE);
    }

    if (still) {
        /* A fixed moment of a recording, for a picture. */
        for (k = 0; k < 207 * TICKS; k++)
            tick();
        set(m_left, MUIA_Numeric_Value, 62);
        set(m_right, MUIA_Numeric_Value, 78);
        set(lamp, MUIA_Lamp_Color, MUIV_Lamp_Color_Ok);
        set(t_state, MUIA_Text_Contents, (IPTR)"Recording");
        if (wave)
            set(wave, MUIA_Waveform_Position, 40000);
        set(b_record, MUIA_Disabled, TRUE);
        set(b_stop, MUIA_Disabled, FALSE);
    }

    set(win, MUIA_Window_Open, TRUE);
    if (lampwin)
        set(lampwin, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_RECORD:
            if (!still) {
                recording = TRUE;
                count = ticks = 0;
                set(b_record, MUIA_Disabled, TRUE);
                set(b_stop, MUIA_Disabled, FALSE);
            }
            logline("record");
            break;
        case ID_STOP:
            stop();
            logline("stop");
            break;
        case ID_SELECT: {
            static char line[60];
            IPTR sel = 0;
            get(wave, MUIA_Waveform_Selected, &sel);
            /* The class reports the click; the program moves the marker. */
            set(wave, MUIA_Waveform_Position, sel);
            snprintf(line, sizeof(line), "select: %lu of 65535", (unsigned long)sel);
            logline(line);
            break;
        }
        case ID_CLOSE:
        case MUIV_Application_ReturnID_Quit:
            running = 0;
            break;
        }
        if (!running)
            break;
        if (recording) {
            /* No timer here: wait a tenth of a second between updates. */
            if (id == 0) {
                Delay(50 / TICKS);
                tick();
                if (ticks >= MAXSEC * TICKS)
                    stop();
            }
            if (SetSignal(0, SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C)
                running = 0;
        } else if (sigs) {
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

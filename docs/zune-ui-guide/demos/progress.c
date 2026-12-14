/*
    Demonstration for the Zune UI Guide page "Progress".

    One window, three cases:

    1. Known amount of work: a Gauge that fills once, with a Stop button.
    2. Unknown duration: a Busy bar that is still while nothing runs and
       moves only while the program works.
    3. The end of an operation: the same kind of Gauge, ending either in
       "done" or in an error that names what was and was not done.

    The "work" is simulated: one step per timer tick in the main loop.

    Usage: progress [AUTO] [CHECK] [BUSY=<path of a Busy.mcc>]
      AUTO   starts all three cases at once (case 3 ends in an error), for
             screenshots without clicking.
      CHECK  prints a few Gauge attribute checks and quits without opening
             the window.
      BUSY   opens that Busy.mcc file first, so that it is the class used
             (run "Avail FLUSH" before, so no other copy is loaded).
*/

#include <exec/types.h>
#include <dos/dos.h>
#include <devices/timer.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <clib/alib_protos.h>
#include <libraries/mui.h>
#include <mui/Busy_mcc.h>

#include <stdio.h>

struct Library *MUIMasterBase;

enum { ID_START1 = 1, ID_STOP1, ID_START2, ID_START3, ID_STOP3 };

#define TICK_MICROS 50000   /* one simulated step every 50 ms */
#define SEARCH_TICKS 80     /* case 2 takes 4 s */
#define FILES 240           /* case 3 copies 240 "files", 4 per tick */
#define FAIL_AT 144

static Object *app, *win;
static Object *g1, *st1, *bt_start1, *bt_stop1;
static Object *busy, *st2, *bt_start2;
static Object *g3, *st3, *cy3, *bt_start3, *bt_stop3;

static int run1 = -1, run2 = -1, run3 = -1;   /* -1: not running */
static char msg3[100];

static const char *outcomes[] = { "Completes", "Fails part way", NULL };

static void start1(void)
{
    run1 = 0;
    set(g1, MUIA_Gauge_Current, 0);
    set(st1, MUIA_Text_Contents, "Rendering: line 0 of 100");
    set(bt_start1, MUIA_Disabled, TRUE);
    set(bt_stop1, MUIA_Disabled, FALSE);
}

static void end1(const char *text)
{
    run1 = -1;
    set(st1, MUIA_Text_Contents, text);
    set(bt_start1, MUIA_Disabled, FALSE);
    set(bt_stop1, MUIA_Disabled, TRUE);
}

static void stop1(void)
{
    static char buf[80];

    snprintf(buf, sizeof(buf), "Stopped at line %d of 100. Render again to start over.", run1);
    end1(buf);
}

static void step1(void)
{
    static char buf[60];

    run1++;
    set(g1, MUIA_Gauge_Current, run1);
    snprintf(buf, sizeof(buf), "Rendering: line %d of 100", run1);
    set(st1, MUIA_Text_Contents, buf);
    if (run1 >= 100)
        end1("Done: 100 lines rendered.");
}

static void start2(void)
{
    run2 = 0;
    set(busy, MUIA_Busy_Speed, MUIV_Busy_Speed_User);
    set(st2, MUIA_Text_Contents, "Searching all volumes...");
    set(bt_start2, MUIA_Disabled, TRUE);
}

static void step2(void)
{
    if (++run2 < SEARCH_TICKS)
        return;
    run2 = -1;
    set(busy, MUIA_Busy_Speed, MUIV_Busy_Speed_Off);
    set(st2, MUIA_Text_Contents, "Done: 12 matching files found.");
    set(bt_start2, MUIA_Disabled, FALSE);
}

static void start3(void)
{
    run3 = 0;
    set(g3, MUIA_Gauge_Current, 0);
    set(st3, MUIA_Text_Contents, "Copying file 0 of 240");
    set(bt_start3, MUIA_Disabled, TRUE);
    set(cy3, MUIA_Disabled, TRUE);
    set(bt_stop3, MUIA_Disabled, FALSE);
}

static void end3(const char *text)
{
    run3 = -1;
    set(st3, MUIA_Text_Contents, text);
    set(bt_start3, MUIA_Disabled, FALSE);
    set(cy3, MUIA_Disabled, FALSE);
    set(bt_stop3, MUIA_Disabled, TRUE);
}

static void stop3(void)
{
    snprintf(msg3, sizeof(msg3), "Stopped: files 1-%d of %d were copied.", run3, FILES);
    end3(msg3);
}

static void step3(void)
{
    IPTR outcome = 0;

    get(cy3, MUIA_Cycle_Active, &outcome);
    run3 += 4;
    if (outcome == 1 && run3 >= FAIL_AT)
    {
        /* The bar stays where the work stopped. */
        set(g3, MUIA_Gauge_Current, FAIL_AT);
        snprintf(msg3, sizeof(msg3),
                 "Disk full at file %d of %d. Files 1-%d were copied.",
                 FAIL_AT + 1, FILES, FAIL_AT);
        end3(msg3);
        return;
    }
    set(g3, MUIA_Gauge_Current, run3);
    snprintf(msg3, sizeof(msg3), "Copying file %d of %d", run3, FILES);
    set(st3, MUIA_Text_Contents, msg3);
    if (run3 >= FILES)
    {
        snprintf(msg3, sizeof(msg3), "Done: %d files copied.", FILES);
        end3(msg3);
    }
}

static int check(BOOL ok, const char *what, IPTR got)
{
    printf("%s: %s (got %lu)\n", ok ? "SAME" : "DIFFERS", what, (unsigned long)got);
    return ok ? 0 : 1;
}

/* Attribute behaviour that the page describes, measured on the running
   system. "DIFFERS" marks a difference from the MUI 3.8 autodoc, not a
   failure of this program. */
static int run_checks(void)
{
    Object *g;
    IPTR v = 0;
    int diffs = 0;

    g = GaugeObject, MUIA_Gauge_Horiz, TRUE, MUIA_Gauge_Max, 100, End;
    if (!g)
    {
        printf("cannot create a Gauge\n");
        return 20;
    }
    get(g, MUIA_Gauge_Max, &v);
    diffs += check(v == 100, "Max is 100 as set", v);
    set(g, MUIA_Gauge_Current, 150);
    get(g, MUIA_Gauge_Current, &v);
    printf("INFO: Current set to 150 with Max 100 reads back %lu\n", (unsigned long)v);

    set(g, MUIA_Gauge_Divide, 10);
    set(g, MUIA_Gauge_Current, 500);
    get(g, MUIA_Gauge_Current, &v);
    diffs += check(v == 50, "Divide 10: Current 500 reads back 50", v);
    set(g, MUIA_Gauge_InfoText, "%ld %%");
    get(g, MUIA_Gauge_Current, &v);
    diffs += check(v == 50, "setting InfoText afterwards leaves Current at 50", v);
    set(g, MUIA_Gauge_Max, 200);
    get(g, MUIA_Gauge_Current, &v);
    diffs += check(v == 50, "setting Max afterwards leaves Current at 50", v);
    MUI_DisposeObject(g);

    printf("%d difference(s)\n", diffs);
    return 0;
}

int main(void)
{
    IPTR args[3] = { 0, 0, 0 };
    struct RDArgs *rda;
    struct Library *own = NULL;
    struct MsgPort *tport = NULL;
    struct timerequest *treq = NULL;
    BOOL timer_out = FALSE, running = TRUE;
    ULONG sigs = 0, waitmask, tsig;
    int rc = 0;

    rda = ReadArgs("AUTO/S,CHECK/S,BUSY/K", args, NULL);
    if (!rda)
    {
        PrintFault(IoErr(), "progress");
        return 10;
    }
    if (args[2])
    {
        own = OpenLibrary((CONST_STRPTR)args[2], 0);
        if (!own)
        {
            printf("cannot open %s\n", (char *)args[2]);
            FreeArgs(rda);
            return 20;
        }
        printf("using %s\n", (char *)args[2]);
    }
    MUIMasterBase = OpenLibrary("muimaster.library", 0);
    if (!MUIMasterBase)
    {
        printf("cannot open muimaster.library\n");
        rc = 20;
        goto out;
    }
    if (args[1])
    {
        rc = run_checks();
        goto out;
    }

    app = ApplicationObject,
        MUIA_Application_Title, "Progress",
        MUIA_Application_Base, "ZUIGPROGRESS",
        SubWindow, win = WindowObject,
            MUIA_Window_Title, "Progress: Gauge and Busy",
            MUIA_Window_ID, MAKE_ID('Z', 'P', 'R', 'G'),
            /* A Text object measures its contents once, when the window
               opens, and does not widen it for a longer message later. */
            MUIA_Window_Width, MUIV_Window_Width_Visible(60),
            WindowContents, VGroup,
                Child, VGroup, GroupFrameT("1. Known amount of work"),
                    Child, g1 = GaugeObject, GaugeFrame,
                        MUIA_Gauge_Horiz, TRUE,
                        MUIA_Gauge_Max, 100,
                        MUIA_Gauge_InfoText, "%ld %%",
                        End,
                    Child, st1 = TextObject, MUIA_Text_Contents, "Ready.", End,
                    Child, HGroup,
                        Child, bt_start1 = SimpleButton("_Render"),
                        Child, bt_stop1 = SimpleButton("_Stop"),
                        End,
                    End,
                Child, VGroup, GroupFrameT("2. Unknown duration"),
                    Child, busy = BusyObject, GaugeFrame,
                        MUIA_Busy_Speed, MUIV_Busy_Speed_Off,
                        End,
                    Child, st2 = TextObject, MUIA_Text_Contents, "Ready.", End,
                    Child, bt_start2 = SimpleButton("S_earch"),
                    End,
                Child, VGroup, GroupFrameT("3. Done or not done"),
                    Child, g3 = GaugeObject, GaugeFrame,
                        MUIA_Gauge_Horiz, TRUE,
                        MUIA_Gauge_Max, FILES,
                        /* Without any info text a horizontal Gauge can be
                           as thin as its frame; an empty one gives it the
                           height of a text line (MUI 3.8 autodoc). */
                        MUIA_Gauge_InfoText, "",
                        End,
                    Child, st3 = TextObject, MUIA_Text_Contents, "Ready.", End,
                    Child, HGroup,
                        Child, Label1("Outcome:"),
                        Child, cy3 = CycleObject, MUIA_Cycle_Entries, outcomes, End,
                        Child, bt_start3 = SimpleButton("_Copy"),
                        Child, bt_stop3 = SimpleButton("S_top"),
                        End,
                    End,
                End,
            End,
        End;
    if (!app)
    {
        printf("cannot create the application (Busy.mcc missing?)\n");
        rc = 20;
        goto out;
    }

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE,
             app, 2, MUIM_Application_ReturnID, MUIV_Application_ReturnID_Quit);
    DoMethod(bt_start1, MUIM_Notify, MUIA_Pressed, FALSE,
             app, 2, MUIM_Application_ReturnID, ID_START1);
    DoMethod(bt_stop1, MUIM_Notify, MUIA_Pressed, FALSE,
             app, 2, MUIM_Application_ReturnID, ID_STOP1);
    DoMethod(bt_start2, MUIM_Notify, MUIA_Pressed, FALSE,
             app, 2, MUIM_Application_ReturnID, ID_START2);
    DoMethod(bt_start3, MUIM_Notify, MUIA_Pressed, FALSE,
             app, 2, MUIM_Application_ReturnID, ID_START3);
    DoMethod(bt_stop3, MUIM_Notify, MUIA_Pressed, FALSE,
             app, 2, MUIM_Application_ReturnID, ID_STOP3);
    set(bt_stop1, MUIA_Disabled, TRUE);
    set(bt_stop3, MUIA_Disabled, TRUE);

    tport = CreateMsgPort();
    treq = tport ? (struct timerequest *)CreateIORequest(tport, sizeof(*treq)) : NULL;
    if (!treq || OpenDevice(TIMERNAME, UNIT_MICROHZ, (struct IORequest *)treq, 0))
    {
        printf("cannot open timer.device\n");
        if (treq)
            DeleteIORequest((struct IORequest *)treq);
        treq = NULL;
        rc = 20;
        goto out;
    }
    tsig = 1UL << tport->mp_SigBit;

    set(win, MUIA_Window_Open, TRUE);
    if (args[0])
    {
        set(cy3, MUIA_Cycle_Active, 1);
        start1();
        start2();
        start3();
    }

    while (running)
    {
        /* sigs holds the signals that arrived; NewInput replaces it with the
           ones to wait for, or with 0 when it returned an ID. Timer ticks
           are handled here and never passed to NewInput as "0", which
           would make Zune service every input source. */
        ULONG id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);

        switch (id)
        {
            case MUIV_Application_ReturnID_Quit: running = FALSE; break;
            case ID_START1: start1(); break;
            case ID_STOP1: stop1(); break;
            case ID_START2: start2(); break;
            case ID_START3: start3(); break;
            case ID_STOP3: stop3(); break;
        }
        if (!running || !sigs)
            continue;

        waitmask = sigs;
        for (;;)
        {
            ULONG got;

            /* A tick is wanted only while something runs. */
            if (!timer_out && (run1 >= 0 || run2 >= 0 || run3 >= 0))
            {
                treq->tr_node.io_Command = TR_ADDREQUEST;
                treq->tr_time.tv_secs = 0;
                treq->tr_time.tv_micro = TICK_MICROS;
                SendIO((struct IORequest *)treq);
                timer_out = TRUE;
            }
            got = Wait(waitmask | tsig | SIGBREAKF_CTRL_C);
            if (got & SIGBREAKF_CTRL_C)
            {
                running = FALSE;
                break;
            }
            if ((got & tsig) && timer_out && CheckIO((struct IORequest *)treq))
            {
                WaitIO((struct IORequest *)treq);
                timer_out = FALSE;
                if (run1 >= 0) step1();
                if (run2 >= 0) step2();
                if (run3 >= 0) step3();
            }
            if (got & waitmask)
            {
                sigs = got & waitmask;
                break;
            }
        }
    }

out:
    if (treq)
    {
        if (timer_out)
        {
            AbortIO((struct IORequest *)treq);
            WaitIO((struct IORequest *)treq);
        }
        CloseDevice((struct IORequest *)treq);
        DeleteIORequest((struct IORequest *)treq);
    }
    if (tport)
        DeleteMsgPort(tport);
    if (app)
        MUI_DisposeObject(app);
    if (MUIMasterBase)
        CloseLibrary(MUIMasterBase);
    if (own)
        CloseLibrary(own);
    FreeArgs(rda);
    return rc;
}

/*
    Demonstration for the Zune UI Guide page "Discrete slider"
    (Stepslider.mcc, or zunekit's zk_steps).

    One window, three groups:

    1. Compression: four named steps, applied only when Pack is pressed.
       The program maps each step to a compression level of its own.
    2. Preview quality: three steps, applied at once; the line under it
       changes as the slider moves.
    3. Detail: a slider that a checkbox enables and disables, with long step
       names shown on a line of their own.

    Nothing is packed and no preview is made: the program only shows what it
    would do.

    Usage: discrete-slider [LOG <file>]
      LOG  appends a line for every value the sliders report, for tests
           driven from outside.

    Build for a system that has Stepslider.mcc (mainline AROS):
      x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign \
          -DUSE_STEPSLIDER -o discrete-slider discrete-slider.c

    Build with zk_steps.c from zunekit's src/, for any system:
      x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign \
          -I<zunekit>/src -o discrete-slider discrete-slider.c \
          <zunekit>/src/zk_steps.c
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <clib/alib_protos.h>
#ifdef USE_STEPSLIDER
#include <zune/stepslider.h>
#else
#include "zk_steps.h"
#endif

struct Library *MUIMasterBase;

enum { ID_LEVEL = 1, ID_PACK, ID_QUALITY, ID_DETAIL, ID_ENABLE };

/* What the steps mean is the program's business: the slider only gives an
   index. */
static const char *level_names[] = { "Store only", "Fast", "Normal", "Best" };
static const int level_values[] = { 0, 1, 6, 9 };
static const char *quality_names[] = { "Low", "Medium", "High" };
static const char *quality_sizes[] = { "160 x 120", "320 x 240", "640 x 480" };
static const char *detail_names[] = {
    "Names only",
    "Names, sizes and dates",
    "Everything, including comments and protection bits",
};

static Object *app, *level, *t_level, *t_pack, *quality, *t_quality, *t_preview;
static Object *detail, *t_detail, *cb_detail;
static BPTR logfh;
static char buf[120];

static LONG value_of(Object *o)
{
    IPTR v = 0;
    get(o, MUIA_Numeric_Value, &v);
    return (LONG)v;
}

static void logline(const char *what, LONG v, const char *name)
{
    if (!logfh)
        return;
    snprintf(buf, sizeof(buf), "%s %ld %s\n", what, (long)v, name);
    FPuts(logfh, buf);
    Flush(logfh);
}

static void show_level(void)
{
    LONG v = value_of(level);
    set(t_level, MUIA_Text_Contents, level_names[v]);
    logline("compression", v, level_names[v]);
}

static void show_quality(void)
{
    static char line[60];
    LONG v = value_of(quality);
    set(t_quality, MUIA_Text_Contents, quality_names[v]);
    snprintf(line, sizeof(line), "Preview size: %s", quality_sizes[v]);
    set(t_preview, MUIA_Text_Contents, line);
    logline("quality", v, quality_names[v]);
}

static void show_detail(void)
{
    LONG v = value_of(detail);
    set(t_detail, MUIA_Text_Contents, detail_names[v]);
    logline("detail", v, detail_names[v]);
}

static void pack(void)
{
    static char line[100];
    LONG v = value_of(level);
    snprintf(line, sizeof(line), "Would pack with %s (level %d).", level_names[v],
             level_values[v]);
    set(t_pack, MUIA_Text_Contents, line);
    logline("pack", v, level_names[v]);
}

#ifdef USE_STEPSLIDER
/* The class takes its steps from the Numeric range: 0 to count - 1. */
static Object *steps_new(LONG count, LONG value, struct TagItem *more)
{
    return MUI_NewObject(MUIC_Stepslider,
        MUIA_Numeric_Min, 0,
        MUIA_Numeric_Max, count - 1,
        MUIA_Numeric_Value, value,
        TAG_MORE, (IPTR)more);
}
#else
#define steps_new zk_steps_new
#endif

int main(int argc, char **argv)
{
    /* Space sets a Numeric gadget to its default: give each slider one. */
    struct TagItem level_tags[] = {
        { MUIA_CycleChain, 1 }, { MUIA_Numeric_Default, 2 }, { TAG_DONE, 0 } };
    struct TagItem quality_tags[] = {
        { MUIA_CycleChain, 1 }, { MUIA_Numeric_Default, 1 }, { TAG_DONE, 0 } };
    struct TagItem detail_tags[] = {
        { MUIA_CycleChain, 1 }, { MUIA_Numeric_Default, 0 }, { MUIA_Disabled, TRUE },
        { TAG_DONE, 0 } };
    Object *win, *b_pack;
    ULONG sigs = 0;
    int k, rc = 0;

    for (k = 1; k < argc; k++)
        if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;
#ifndef USE_STEPSLIDER
    if (!zk_steps_init()) {
        PutStr("could not create the slider class\n");
        rc = 20;
        goto out;
    }
#endif
    level = steps_new(4, 2, level_tags);
    quality = steps_new(3, 1, quality_tags);
    detail = steps_new(3, 0, detail_tags);

    app = level && quality && detail ? ApplicationObject,
        MUIA_Application_Title, (IPTR)"DiscreteSlider",
        MUIA_Application_Base, (IPTR)"ZUIGSTEPS",
        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Discrete slider",
            MUIA_Window_ID, MAKE_ID('Z', 'S', 'T', 'P'),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(VGroup, GroupFrameT("Applied when you pack"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)Label1("Compression"),
                        Child, (IPTR)Label1("Faster"),
                        Child, (IPTR)level,
                        Child, (IPTR)Label1("Smaller"),
                        /* As wide as the longest name, so the slider does not
                           move when the name changes. */
                        Child, (IPTR)(t_level = TextObject,
                            MUIA_Text_PreParse, (IPTR)"\33b",
                            MUIA_FixWidthTxt, (IPTR)"Store only",
                        End),
                    End),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)(t_pack = TextObject,
                            MUIA_Text_Contents, (IPTR)"Nothing packed yet.",
                        End),
                        Child, (IPTR)(b_pack = SimpleButton("_Pack")),
                    End),
                End),
                Child, (IPTR)(VGroup, GroupFrameT("Applied at once"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)Label1("Preview quality"),
                        Child, (IPTR)Label1("Low"),
                        Child, (IPTR)quality,
                        Child, (IPTR)Label1("High"),
                        Child, (IPTR)(t_quality = TextObject,
                            MUIA_Text_PreParse, (IPTR)"\33b",
                            MUIA_FixWidthTxt, (IPTR)"Medium",
                        End),
                    End),
                    Child, (IPTR)(t_preview = TextObject, End),
                End),
                Child, (IPTR)(VGroup, GroupFrameT("Long step names"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)(cb_detail = MUI_MakeObject(MUIO_Checkmark,
                                                                (IPTR)"_Show a list")),
                        Child, (IPTR)LLabel1("_Show a list"),
                        Child, (IPTR)HSpace(0),
                    End),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)Label1("Detail"),
                        Child, (IPTR)detail,
                    End),
                    /* A long name gets a line of its own, under the slider. */
                    Child, (IPTR)(t_detail = TextObject, End),
                End),
            End),
        End),
    End : NULL;
    if (!app) {
        /* A failed application disposes the children it was given; the
           sliders were only given to it if all three exist. */
        if (!(level && quality && detail)) {
            if (level) MUI_DisposeObject(level);
            if (quality) MUI_DisposeObject(quality);
            if (detail) MUI_DisposeObject(detail);
        }
        PutStr("could not create the window\n");
        rc = 20;
        goto out;
    }

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, MUIV_Application_ReturnID_Quit);
    DoMethod(level, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_LEVEL);
    DoMethod(quality, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_QUALITY);
    DoMethod(detail, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_DETAIL);
    DoMethod(b_pack, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_PACK);
    DoMethod(cb_detail, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)detail, 3,
             MUIM_Set, MUIA_Disabled, MUIV_NotTriggerValue);

    show_level();
    show_quality();
    show_detail();
    set(win, MUIA_Window_Open, TRUE);

    for (;;) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        if (id == (IPTR)MUIV_Application_ReturnID_Quit)
            break;
        switch (id) {
        case ID_LEVEL:   show_level();   break;   /* only the name changes */
        case ID_PACK:    pack();         break;   /* the level is used here */
        case ID_QUALITY: show_quality(); break;   /* used at once */
        case ID_DETAIL:  show_detail();  break;
        }
        if (sigs) {
            sigs = Wait(sigs | SIGBREAKF_CTRL_C);
            if (sigs & SIGBREAKF_CTRL_C)
                break;
        }
    }

out:
    if (app)
        MUI_DisposeObject(app);
#ifndef USE_STEPSLIDER
    zk_steps_exit();
#endif
    CloseLibrary(MUIMasterBase);
    if (logfh)
        Close(logfh);
    return rc;
}

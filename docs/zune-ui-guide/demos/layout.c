/*
    Demonstration for the Zune UI Guide pages "Layout and grouping" and
    "Groups and layout".

    An "Export picture" window: the settings a paint program asks for
    before it writes a picture to disk. The settings are in three groups
    (Format, Size, Destination); an optional fourth (Metadata) is shown
    with a checkbox. Labels are right-aligned in a column, fields stretch
    with the window, and the number fields are only as wide as a number.

    Nothing is exported: Export only reports the chosen settings.

    Usage: layout [PROBLEM] [NOFRAMES] [ALIGN] [GERMAN] [SMALL|WIDE] [LOG <file>]
      PROBLEM   the same settings without groups or a label column, and
                buttons that take a share of the window's width
      NOFRAMES  groups separated by titled bars instead of frames
      ALIGN     one label width for all groups, so the fields of every
                group start at the same place
      GERMAN    German labels, to see how longer texts change the layout
      SMALL     open the window at its smallest size
      WIDE      open the window wider than it needs
      LOG       appends a line for every action, for tests driven from
                outside
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <libraries/asl.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum { ID_EXPORT = 1, ID_CANCEL, ID_FORMAT };

enum {
    T_TITLE, T_FORMAT_GROUP, T_SIZE_GROUP, T_DEST_GROUP, T_META_GROUP,
    T_FILE_FORMAT, T_QUALITY, T_TRANSPARENCY, T_WIDTH, T_HEIGHT, T_PIXELS,
    T_PROPORTIONS, T_NAME, T_AUTHOR, T_DATE, T_SHOW_META, T_EXPORT, T_CANCEL,
    T_COUNT
};

static const char *english[T_COUNT] = {
    "Export picture", "Format", "Size", "Destination", "Metadata",
    "File _format", "_Quality", "Keep _transparency", "Width", "Height",
    "pixels", "Keep _proportions", "Name", "Author", "Include the _date",
    "Show _metadata", "_Export", "_Cancel",
};

/* ISO-8859-1, the character set of the AROS fonts. */
static const char *german[T_COUNT] = {
    "Bild exportieren", "Format", "Gr\xf6\xdf" "e", "Ziel", "Metadaten",
    "Datei_format", "_Qualit\xe4t", "_Transparenz beibehalten", "Breite",
    "H\xf6he", "Pixel", "_Seitenverh\xe4ltnis beibehalten", "Name",
    "Autor", "_Datum aufnehmen", "_Metadaten anzeigen", "_Exportieren",
    "_Abbrechen",
};

static const char *formats[] = { "PNG", "JPEG", "ILBM", NULL };

static const char **txt = english;
static BPTR logfh;

static Object *cy_format, *sl_quality, *cb_alpha, *s_width, *s_height, *cb_prop;
static Object *s_name, *s_author, *cb_date, *cb_meta, *g_meta;
static Object *b_export, *b_cancel;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* A checkbox with its label on the right, as one row. */
static Object *checkbox(Object **cb, const char *label)
{
    return HGroup,
        Child, (IPTR)(*cb = MUI_MakeObject(MUIO_Checkmark, (IPTR)label)),
        Child, (IPTR)LLabel1(label),
        Child, (IPTR)HSpace(0),
    End;
}

/* A number field: as wide as five digits, since that is all it holds.
   Fields get no shortcut letter: in Zune the letter of a field's label
   does not move the cursor into the field. */
static Object *number(const char *contents)
{
    return StringObject, StringFrame,
        MUIA_String_Contents, (IPTR)contents,
        MUIA_String_Accept, (IPTR)"0123456789",
        MUIA_String_MaxLen, 6,
        MUIA_String_Format, MUIV_String_Format_Right,
        MUIA_FixWidthTxt, (IPTR)"00000",
        MUIA_CycleChain, 1,
    End;
}

static Object *text_field(const char *contents)
{
    return StringObject, StringFrame,
        MUIA_String_Contents, (IPTR)contents,
        MUIA_CycleChain, 1,
    End;
}

static BOOL align_labels;
static char longest[40];

/* The width of the longest label of the window, without its '_'. */
static void find_longest(void)
{
    static const int labels[] = { T_FILE_FORMAT, T_QUALITY, T_WIDTH, T_HEIGHT, T_NAME, T_AUTHOR };
    int i, j, k;
    for (i = 0; i < (int)(sizeof(labels) / sizeof(labels[0])); i++) {
        const char *l = txt[labels[i]];
        char plain[40];
        for (j = k = 0; l[j] && k < (int)sizeof(plain) - 1; j++)
            if (l[j] != '_')
                plain[k++] = l[j];
        plain[k] = 0;
        if (k > (int)strlen(longest))
            strcpy(longest, plain);
    }
}

/* A label for a field. frame is MUIV_Frame_ImageButton beside a cycle
   or checkbox and MUIV_Frame_String beside a text field: the label takes
   the frame's height (not its width, and it is not drawn), so its text
   sits on the same line as the field's. With ALIGN, every label is as
   wide as the longest one, so separate groups line up. */
static Object *field_label(const char *text, LONG frame)
{
    if (!align_labels)
        return MUI_MakeObject(MUIO_Label, (IPTR)text,
                              frame == MUIV_Frame_String ? MUIO_Label_DoubleFrame
                                                         : MUIO_Label_SingleFrame);
    return TextObject,
        MUIA_Frame, frame,
        MUIA_FramePhantomHoriz, TRUE,
        MUIA_Weight, 0,
        MUIA_Text_PreParse, (IPTR)"\33r",
        MUIA_Text_HiCharIdx, '_',
        MUIA_Text_Contents, (IPTR)text,
        MUIA_FixWidthTxt, (IPTR)longest,
    End;
}

static char key_of(const char *label)
{
    const char *u = strchr(label, '_');
    return u ? (char)(u[1] | 0x20) : 0;
}

static void make_controls(void)
{
    cy_format = CycleObject,
        MUIA_Cycle_Entries, (IPTR)formats,
        MUIA_ControlChar, key_of(txt[T_FILE_FORMAT]),
        MUIA_CycleChain, 1,
    End;
    sl_quality = SliderObject,
        MUIA_Numeric_Min, 1,
        MUIA_Numeric_Max, 100,
        MUIA_Numeric_Value, 90,
        MUIA_ControlChar, key_of(txt[T_QUALITY]),
        MUIA_CycleChain, 1,
    End;
    s_width = number("1024");
    s_height = number("768");
    s_name = text_field("RAM:Holiday.png");
    s_author = text_field("");
}

/* The window as it should be: settings grouped by subject, labels in a
   right-aligned column, fields starting at one edge. */
static Object *grouped(BOOL frames)
{
    Object *g_format, *g_size, *g_dest, *g_author;

    g_format = ColGroup(2),
        Child, (IPTR)field_label(txt[T_FILE_FORMAT], MUIV_Frame_ImageButton), Child, (IPTR)cy_format,
        Child, (IPTR)field_label(txt[T_QUALITY], MUIV_Frame_ImageButton),     Child, (IPTR)sl_quality,
        Child, (IPTR)Label1(""),
        Child, (IPTR)checkbox(&cb_alpha, txt[T_TRANSPARENCY]),
    End;
    g_size = ColGroup(2),
        Child, (IPTR)field_label(txt[T_WIDTH], MUIV_Frame_String),
        Child, (IPTR)(HGroup,
            Child, (IPTR)s_width, Child, (IPTR)LLabel2(txt[T_PIXELS]),
            Child, (IPTR)HSpace(0),
        End),
        Child, (IPTR)field_label(txt[T_HEIGHT], MUIV_Frame_String),
        Child, (IPTR)(HGroup,
            Child, (IPTR)s_height, Child, (IPTR)LLabel2(txt[T_PIXELS]),
            Child, (IPTR)HSpace(0),
        End),
        Child, (IPTR)Label1(""),
        Child, (IPTR)checkbox(&cb_prop, txt[T_PROPORTIONS]),
    End;
    g_dest = ColGroup(2),
        Child, (IPTR)field_label(txt[T_NAME], MUIV_Frame_String),
        Child, (IPTR)(PopaslObject,
            MUIA_Popstring_String, (IPTR)s_name,
            MUIA_Popstring_Button, (IPTR)PopButton(MUII_PopFile),
            ASLFR_TitleText, (IPTR)txt[T_TITLE],
            ASLFR_DoSaveMode, TRUE,
        End),
    End;
    g_author = ColGroup(2),
        Child, (IPTR)field_label(txt[T_AUTHOR], MUIV_Frame_String), Child, (IPTR)s_author,
        Child, (IPTR)Label1(""),
        Child, (IPTR)checkbox(&cb_date, txt[T_DATE]),
    End;

    if (frames) {
        return VGroup,
            Child, (IPTR)(VGroup, GroupFrameT(txt[T_FORMAT_GROUP]), Child, (IPTR)g_format, End),
            Child, (IPTR)(VGroup, GroupFrameT(txt[T_SIZE_GROUP]), Child, (IPTR)g_size, End),
            Child, (IPTR)(VGroup, GroupFrameT(txt[T_DEST_GROUP]), Child, (IPTR)g_dest, End),
            Child, (IPTR)(g_meta = VGroup, GroupFrameT(txt[T_META_GROUP]),
                MUIA_ShowMe, FALSE,
                Child, (IPTR)g_author,
            End),
        End;
    }
    return VGroup,
        Child, (IPTR)MUI_MakeObject(MUIO_BarTitle, (IPTR)txt[T_FORMAT_GROUP]),
        Child, (IPTR)g_format,
        Child, (IPTR)MUI_MakeObject(MUIO_BarTitle, (IPTR)txt[T_SIZE_GROUP]),
        Child, (IPTR)g_size,
        Child, (IPTR)MUI_MakeObject(MUIO_BarTitle, (IPTR)txt[T_DEST_GROUP]),
        Child, (IPTR)g_dest,
        Child, (IPTR)(g_meta = VGroup,
            MUIA_ShowMe, FALSE,
            Child, (IPTR)MUI_MakeObject(MUIO_BarTitle, (IPTR)txt[T_META_GROUP]),
            Child, (IPTR)g_author,
        End),
    End;
}

/* The same settings, each row built on its own: every field starts
   where its label ends, and nothing shows what belongs together. */
static Object *ungrouped(void)
{
    return VGroup,
        Child, (IPTR)(HGroup, Child, (IPTR)Label1(txt[T_FILE_FORMAT]), Child, (IPTR)cy_format, End),
        Child, (IPTR)(HGroup, Child, (IPTR)Label1(txt[T_QUALITY]), Child, (IPTR)sl_quality, End),
        Child, (IPTR)checkbox(&cb_alpha, txt[T_TRANSPARENCY]),
        Child, (IPTR)(HGroup, Child, (IPTR)Label2(txt[T_WIDTH]), Child, (IPTR)s_width,
                      Child, (IPTR)LLabel2(txt[T_PIXELS]), Child, (IPTR)HSpace(0), End),
        Child, (IPTR)(HGroup, Child, (IPTR)Label2(txt[T_HEIGHT]), Child, (IPTR)s_height,
                      Child, (IPTR)LLabel2(txt[T_PIXELS]), Child, (IPTR)HSpace(0), End),
        Child, (IPTR)checkbox(&cb_prop, txt[T_PROPORTIONS]),
        Child, (IPTR)(HGroup, Child, (IPTR)Label2(txt[T_NAME]),
            Child, (IPTR)(PopaslObject,
                MUIA_Popstring_String, (IPTR)s_name,
                MUIA_Popstring_Button, (IPTR)PopButton(MUII_PopFile),
            End),
        End),
        Child, (IPTR)(g_meta = HGroup, MUIA_ShowMe, FALSE,
            Child, (IPTR)Label2(txt[T_AUTHOR]), Child, (IPTR)s_author,
            Child, (IPTR)checkbox(&cb_date, txt[T_DATE]),
        End),
    End;
}

/* Export at the left edge, Cancel at the right. Weight 0 keeps each
   button at its own width; without it the buttons and the space between
   them share a wider window equally. */
static Object *buttons(BOOL problem)
{
    b_export = SimpleButton(txt[T_EXPORT]);
    b_cancel = SimpleButton(txt[T_CANCEL]);
    if (problem)
        return HGroup,
            Child, (IPTR)b_export, Child, (IPTR)HSpace(0), Child, (IPTR)b_cancel,
        End;
    return HGroup,
        Child, (IPTR)(HGroup, MUIA_HorizWeight, 0, Child, (IPTR)b_export, End),
        Child, (IPTR)HSpace(0),
        Child, (IPTR)(HGroup, MUIA_HorizWeight, 0, Child, (IPTR)b_cancel, End),
    End;
}

static void update_quality(void)
{
    IPTR f = 0;
    get(cy_format, MUIA_Cycle_Active, &f);
    /* Only JPEG has a quality setting; the others are lossless. */
    set(sl_quality, MUIA_Disabled, f != 1);
    /* Only PNG keeps transparency. */
    set(cb_alpha, MUIA_Disabled, f != 0);
}

int main(int argc, char **argv)
{
    Object *app, *win, *content;
    BOOL problem = FALSE, frames = TRUE, small = FALSE, wide = FALSE;
    ULONG sigs = 0;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "PROBLEM")) problem = TRUE;
        else if (!strcmp(argv[k], "NOFRAMES")) frames = FALSE;
        else if (!strcmp(argv[k], "ALIGN")) align_labels = TRUE;
        else if (!strcmp(argv[k], "GERMAN")) txt = german;
        else if (!strcmp(argv[k], "SMALL")) small = TRUE;
        else if (!strcmp(argv[k], "WIDE")) wide = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    find_longest();
    make_controls();
    content = problem ? ungrouped() : grouped(frames);

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Layout",
        MUIA_Application_Base, (IPTR)"ZUIGLAYOUT",
        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)txt[T_TITLE],
            MUIA_Window_Width, small ? MUIV_Window_Width_MinMax(0)
                             : wide ? MUIV_Window_Width_Visible(70)
                             : MUIV_Window_Width_Default,
            MUIA_Window_Height, small ? MUIV_Window_Height_MinMax(0)
                                      : MUIV_Window_Height_Default,
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)content,
                Child, (IPTR)checkbox(&cb_meta, txt[T_SHOW_META]),
                Child, (IPTR)buttons(problem),
            End),
        End),
    End;

    if (!app) {
        PutStr("could not create the application\n");
        rc = 20;
        goto out;
    }

    {
        Object *chain[] = { cb_alpha, cb_prop, cb_date, cb_meta, b_export, b_cancel };
        for (k = 0; k < (int)(sizeof(chain) / sizeof(chain[0])); k++)
            set(chain[k], MUIA_CycleChain, 1);
    }
    set(cb_alpha, MUIA_Selected, TRUE);
    set(cb_prop, MUIA_Selected, TRUE);
    update_quality();

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(b_export, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_EXPORT);
    DoMethod(cy_format, MUIM_Notify, MUIA_Cycle_Active, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FORMAT);
    /* The Metadata group appears and disappears with the checkbox; the
       window grows or shrinks to fit. */
    DoMethod(cb_meta, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)g_meta, 3,
             MUIM_Set, MUIA_ShowMe, MUIV_TriggerValue);

    set(win, MUIA_Window_Open, TRUE);

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_FORMAT:
            update_quality();
            break;
        case ID_EXPORT: {
            static char line[200];
            IPTR f = 0, q = 0, meta = 0;
            STRPTR w = NULL, h = NULL, n = NULL;
            get(cy_format, MUIA_Cycle_Active, &f);
            get(sl_quality, MUIA_Numeric_Value, &q);
            get(s_width, MUIA_String_Contents, &w);
            get(s_height, MUIA_String_Contents, &h);
            get(s_name, MUIA_String_Contents, &n);
            get(cb_meta, MUIA_Selected, &meta);
            snprintf(line, sizeof(line), "export: %s quality %ld, %s x %s, \"%s\", metadata %s",
                     formats[f], (long)q, w ? (char *)w : "", h ? (char *)h : "",
                     n ? (char *)n : "", meta ? "on" : "off");
            logline(line);
            break;
        }
        case ID_CANCEL:
        case MUIV_Application_ReturnID_Quit:
            logline("cancel");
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

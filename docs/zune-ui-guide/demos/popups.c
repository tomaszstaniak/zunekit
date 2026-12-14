/*
    Demonstration for the Zune UI Guide page "Pop-up choosers".

    An "Export picture" window:

    - Folder: a text field with a drawer requester (Popasl);
    - Format: a text field with a list of formats (Poplist);
    - Caption font: a text field with a font requester (Popasl);
    - Licence: a text field with a list in a pop-up window (Popobject);
    - Screen: a text field with the list of public screens (Popscreen).

    Nothing is exported: Export only reports the values.

    Usage: popups [LOG <file>]
      LOG  appends a line for every change, pop-up and action
*/

#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <libraries/asl.h>
#include <aros/asmcall.h>
#include <clib/alib_protos.h>

struct Library *MUIMasterBase;

enum { ID_EXPORT = 1, ID_CANCEL, ID_CHANGE };

static const char *formats[] = { "PNG", "JPEG", "ILBM", "BMP", "GIF", NULL };
static const char *licences[] = {
    "All rights reserved",
    "Public domain",
    "CC BY 4.0",
    "CC BY-SA 4.0",
    "CC BY-NC 4.0",
    NULL
};

static Object *app, *win, *p_folder, *s_folder, *s_name, *s_format, *s_font;
static Object *p_licence, *s_licence, *lv_licence, *s_screen, *b_export, *b_cancel;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* Opening: select the entry that matches the field. */
AROS_UFH3S(BOOL, licence_open,
    AROS_UFHA(struct Hook *, hook, A0),
    AROS_UFHA(Object *, list, A2),
    AROS_UFHA(Object *, str, A1))
{
    AROS_USERFUNC_INIT
    char *s = NULL, *e;
    LONG i;
    get(str, MUIA_String_Contents, &s);
    set(list, MUIA_List_Active, MUIV_List_Active_Off);
    for (i = 0; ; i++) {
        e = NULL;
        DoMethod(list, MUIM_List_GetEntry, i, (IPTR)&e);
        if (!e)
            break;
        if (s && !strcmp(s, e)) {
            set(list, MUIA_List_Active, i);
            break;
        }
    }
    logline("licence: open");
    return TRUE;
    AROS_USERFUNC_EXIT
}

/* Closing with success: copy the chosen entry into the field. */
AROS_UFH3S(void, licence_close,
    AROS_UFHA(struct Hook *, hook, A0),
    AROS_UFHA(Object *, list, A2),
    AROS_UFHA(Object *, str, A1))
{
    AROS_USERFUNC_INIT
    char *e = NULL;
    DoMethod(list, MUIM_List_GetEntry, MUIV_List_GetEntry_Active, (IPTR)&e);
    if (e)
        set(str, MUIA_String_Contents, (IPTR)e);
    logline("licence: chosen");
    AROS_USERFUNC_EXIT
}

static struct Hook open_hook = { { NULL, NULL }, (HOOKFUNC)licence_open, NULL, NULL };
static struct Hook close_hook = { { NULL, NULL }, (HOOKFUNC)licence_close, NULL, NULL };

/* Text fields take no shortcut letter in Zune, so their labels carry
   no "_" (see the Text fields page). */
static Object *field(const char *contents)
{
    return StringObject, StringFrame,
        MUIA_String_Contents, (IPTR)contents,
        MUIA_CycleChain, 1,
    End;
}

static Object *popbutton(ULONG image)
{
    Object *b = PopButton(image);
    if (b)
        set(b, MUIA_CycleChain, 1);
    return b;
}

static const char *contents(Object *o)
{
    char *s = NULL;
    get(o, MUIA_String_Contents, &s);
    return s ? s : "";
}

int main(int argc, char **argv)
{
    ULONG sigs = 0;
    int k, running = 1, rc = 0;

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Popups",
        MUIA_Application_Base, (IPTR)"ZUIGPOPUPS",

        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Export picture",
            MUIA_Window_ID, MAKE_ID('Z', 'P', 'O', 'P'),
            /* Wide enough for paths and the longest licence name. */
            MUIA_Window_Width, MUIV_Window_Width_Visible(45),
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label2("Folder"),
                    Child, (IPTR)(p_folder = PopaslObject,
                        MUIA_Popstring_String, (IPTR)(s_folder = field("RAM:")),
                        MUIA_Popstring_Button, (IPTR)popbutton(MUII_PopDrawer),
                        MUIA_Popasl_Type, ASL_FileRequest,
                        ASLFR_TitleText, (IPTR)"Choose a folder",
                        ASLFR_DrawersOnly, TRUE,
                    End),

                    Child, (IPTR)Label2("Name"),
                    Child, (IPTR)(s_name = field("Sunset")),

                    Child, (IPTR)Label2("Format"),
                    Child, (IPTR)(PoplistObject,
                        MUIA_Popstring_String, (IPTR)(s_format = field("PNG")),
                        MUIA_Popstring_Button, (IPTR)popbutton(MUII_PopUp),
                        MUIA_Poplist_Array, (IPTR)formats,
                    End),

                    Child, (IPTR)Label2("Caption font"),
                    Child, (IPTR)(PopaslObject,
                        MUIA_Popstring_String, (IPTR)(s_font = field("ttcourier/14")),
                        MUIA_Popstring_Button, (IPTR)popbutton(MUII_PopUp),
                        MUIA_Popasl_Type, ASL_FontRequest,
                        ASLFO_TitleText, (IPTR)"Choose the caption font",
                    End),

                    Child, (IPTR)Label2("Licence"),
                    Child, (IPTR)(p_licence = PopobjectObject,
                        MUIA_Popstring_String, (IPTR)(s_licence = field("CC BY 4.0")),
                        MUIA_Popstring_Button, (IPTR)popbutton(MUII_PopUp),
                        MUIA_Popobject_StrObjHook, (IPTR)&open_hook,
                        MUIA_Popobject_ObjStrHook, (IPTR)&close_hook,
                        MUIA_Popobject_Object, (IPTR)(lv_licence = ListviewObject,
                            MUIA_Listview_List, (IPTR)(ListObject,
                                InputListFrame,
                                MUIA_List_SourceArray, (IPTR)licences,
                            End),
                        End),
                    End),

                    Child, (IPTR)Label2("Screen"),
                    Child, (IPTR)(PopscreenObject,
                        MUIA_Popstring_String, (IPTR)(s_screen = field("Workbench")),
                        MUIA_Popstring_Button, (IPTR)popbutton(MUII_PopUp),
                    End),
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(b_export = SimpleButton("_Export")),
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

    set(b_export, MUIA_CycleChain, 1);
    set(b_cancel, MUIA_CycleChain, 1);

    /* A Popobject does not close itself: a double click in its list, or
       Return once the list has the focus, accepts the entry. */
    DoMethod(lv_licence, MUIM_Notify, MUIA_Listview_DoubleClick, TRUE,
             (IPTR)p_licence, 2, MUIM_Popstring_Close, TRUE);

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(b_export, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_EXPORT);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    {
        Object *f[] = { s_folder, s_name, s_format, s_font, s_licence, s_screen };
        for (k = 0; k < 6; k++)
            DoMethod(f[k], MUIM_Notify, MUIA_String_Contents, MUIV_EveryTime, (IPTR)app, 2,
                     MUIM_Application_ReturnID, ID_CHANGE);
    }

    set(win, MUIA_Window_Open, TRUE);
    logline("open");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_CHANGE:
        case ID_EXPORT:
        case ID_CANCEL: {
            static char line[400];
            const char *what = id == ID_EXPORT ? "export" : id == ID_CANCEL ? "cancel" : "change";
            snprintf(line, sizeof(line),
                     "%s: folder '%s' name '%s' format '%s' font '%s' licence '%s' screen '%s'",
                     what, contents(s_folder), contents(s_name), contents(s_format),
                     contents(s_font), contents(s_licence), contents(s_screen));
            logline(line);
            if (id != ID_CHANGE)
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
    if (app) {
        /* The requesters run in their own process: wait until they close. */
        IPTR active = 0;
        if (p_folder)
            get(p_folder, MUIA_Popasl_Active, &active);
        if (active)
            PutStr("a requester is still open: close it first\n");
        MUI_DisposeObject(app);
    }
    CloseLibrary(MUIMasterBase);
    if (logfh)
        Close(logfh);
    return rc;
}

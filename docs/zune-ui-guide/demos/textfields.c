/*
    Demonstration for the Zune UI Guide page "Text fields".

    A "Server connection" window, as a file transfer program shows it to
    edit one saved server: a name, a host, a port number, a user name and
    a password, a note of several lines, and the address the program
    builds from them, which the user can read but not edit.

    - The port must be a number from 1 to 65535. The program checks it when
      the user presses Return in the field and when the user presses Save,
      and shows a message beside the field.
    - "Anonymous login" disables the user name and the password.
    - The note uses TextEditor.mcc when it is installed.

    Nothing is saved or connected: Save only reports the settings.

    Usage: textfields [BETTER] [NOINPUT] [LONG] [SMALL] [LOG <file>]
      BETTER   single-line fields made with BetterString.mcc instead of
               Zune's String class
      NOINPUT  show the address in a String field with MUIA_String_NoInput
               instead of a text display
      LONG     start with a long host name
      SMALL    open the window at its smallest size
      LOG      appends a line for every focus change, Return and action
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <libraries/mui.h>
#include <mui/BetterString_mcc.h>
#include <mui/TextEditor_mcc.h>
#include <clib/alib_protos.h>

/* Zune's String class answers to BetterString's NoInput attribute. */
#ifndef MUIA_String_NoInput
#define MUIA_String_NoInput MUIA_BetterString_NoInput
#endif

struct Library *MUIMasterBase;

enum { ID_SAVE = 1, ID_CANCEL, ID_FOCUS, ID_PORT_ACK, ID_ANON, ID_ACK, ID_ADDRESS };

static Object *app, *win;
static Object *s_name, *s_host, *s_port, *cb_anon, *s_user, *s_pass, *ed_note;
static Object *t_port_msg, *v_address, *b_save, *b_cancel;
static BOOL better;
static BPTR logfh;

static void logline(const char *what)
{
    if (logfh) {
        FPuts(logfh, what);
        FPuts(logfh, "\n");
        Flush(logfh);
    }
}

/* Fields get no shortcut letter: in Zune the letter of a field's label
   does not move the cursor into the field. */
static Object *field(const char *contents, struct TagItem *more)
{
    return MUI_NewObject(better ? "BetterString.mcc" : MUIC_String,
        MUIA_Frame, MUIV_Frame_String,
        MUIA_String_Contents, (IPTR)contents,
        MUIA_CycleChain, 1,
        TAG_MORE, (IPTR)more);
}

static const char *name_of(Object *o)
{
    if (o == s_name) return "Name";
    if (o == s_host) return "Host";
    if (o == s_port) return "Port";
    if (o == cb_anon) return "Anonymous login";
    if (o == s_user) return "User";
    if (o == s_pass) return "Password";
    if (o == ed_note) return "Note";
    if (o == v_address) return "Address";
    if (o == b_save) return "Save";
    if (o == b_cancel) return "Cancel";
    return o ? "other" : "none";
}

static STRPTR contents(Object *o)
{
    STRPTR s = NULL;
    get(o, MUIA_String_Contents, &s);
    return s ? s : (STRPTR)"";
}

/* The port is valid when the whole text is a number from 1 to 65535.
   Accept keeps letters from being typed, but text pasted from the
   clipboard is not filtered, so every character is checked here. */
static BOOL valid_port(CONST_STRPTR s)
{
    ULONG v = 0;

    if (*s == '\0')
        return FALSE;
    for (; *s; s++) {
        if (*s < '0' || *s > '9')
            return FALSE;
        v = v * 10 + (*s - '0');
        if (v > 65535)
            return FALSE;
    }
    return v >= 1;
}

static BOOL check_port(void)
{
    if (!valid_port(contents(s_port))) {
        set(t_port_msg, MUIA_Text_Contents, (IPTR)"Enter a port number from 1 to 65535.");
        set(win, MUIA_Window_ActiveObject, (IPTR)s_port);
        logline("port: rejected");
        return FALSE;
    }
    set(t_port_msg, MUIA_Text_Contents, (IPTR)"");
    return TRUE;
}

int main(int argc, char **argv)
{
    Object *slider = NULL, *note;
    BOOL noinput = FALSE, longhost = FALSE, small = FALSE;
    ULONG sigs = 0;
    int k, running = 1, rc = 0;
    static char addr[300];

    for (k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "BETTER")) better = TRUE;
        else if (!strcmp(argv[k], "NOINPUT")) noinput = TRUE;
        else if (!strcmp(argv[k], "LONG")) longhost = TRUE;
        else if (!strcmp(argv[k], "SMALL")) small = TRUE;
        else if (!strcmp(argv[k], "LOG") && k + 1 < argc)
            logfh = Open((STRPTR)argv[++k], MODE_NEWFILE);
    }

    if (!(MUIMasterBase = OpenLibrary("muimaster.library", 0)))
        return 20;

    {
        struct TagItem none[] = { { TAG_DONE, 0 } };
        struct TagItem host[] = { { MUIA_String_Reject, (IPTR)" /:" }, { TAG_DONE, 0 } };
        struct TagItem port[] = {
            { MUIA_String_Accept, (IPTR)"0123456789" },
            { MUIA_String_MaxLen, 6 },
            { MUIA_FixWidthTxt, (IPTR)"000000" },
            { TAG_DONE, 0 } };
        struct TagItem pass[] = { { MUIA_String_Secret, TRUE }, { TAG_DONE, 0 } };

        s_name = field("Work server", none);
        s_host = field(longhost ? "files.archive.cartography.department.example.org"
                                : "ftp.example.org", host);
        s_port = field("21", port);
        s_user = field("mbrown", none);
        s_pass = field("secret", pass);
    }

    /* A note of several lines: TextEditor.mcc, with a scroller of its own.
       Without the class the window still opens, with a message instead. */
    slider = ScrollbarObject, End;
    ed_note = MUI_NewObject("TextEditor.mcc",
        MUIA_Frame, MUIV_Frame_String,
        MUIA_TextEditor_Contents, (IPTR)"Open between 8:00 and 18:00.\nAsk the administrator for a new password.",
        MUIA_TextEditor_Slider, (IPTR)slider,
        MUIA_TextEditor_Rows, 4,
        MUIA_CycleChain, 1,
        TAG_DONE);
    if (ed_note)
        note = HGroup, MUIA_Group_Spacing, 0,
            Child, (IPTR)ed_note, Child, (IPTR)slider, End;
    else {
        MUI_DisposeObject(slider);
        note = TextObject, MUIA_Text_Contents, (IPTR)"(TextEditor.mcc is not installed)", End;
    }

    /* Built by the program from Host and Port: the user reads and copies
       it, but does not edit it. */
    snprintf(addr, sizeof(addr), "ftp://%s:%s/", (char *)contents(s_host), (char *)contents(s_port));
    if (noinput)
        v_address = MUI_NewObject(better ? "BetterString.mcc" : MUIC_String,
            MUIA_Frame, MUIV_Frame_String,
            MUIA_String_Contents, (IPTR)addr,
            MUIA_String_NoInput, TRUE,
            TAG_DONE);
    else
        /* SetMin FALSE: the address changes as the user types, so its
           length when the window opens must not set the window's width. */
        v_address = TextObject, TextFrame,
            MUIA_Background, MUII_TextBack,
            MUIA_Text_Contents, (IPTR)addr,
            MUIA_Text_SetMin, FALSE,
        End;

    app = ApplicationObject,
        MUIA_Application_Title, (IPTR)"Text fields",
        MUIA_Application_Base, (IPTR)"ZUIGTEXT",
        SubWindow, (IPTR)(win = WindowObject,
            MUIA_Window_Title, (IPTR)"Server connection",
            MUIA_Window_Width, small ? MUIV_Window_Width_MinMax(0) : MUIV_Window_Width_Default,
            MUIA_Window_Height, small ? MUIV_Window_Height_MinMax(0) : MUIV_Window_Height_Default,
            WindowContents, (IPTR)(VGroup,
                Child, (IPTR)(ColGroup(2),
                    Child, (IPTR)Label2("Name"), Child, (IPTR)s_name,
                    Child, (IPTR)Label2("Host"), Child, (IPTR)s_host,
                    Child, (IPTR)Label2("Port"),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)s_port,
                        Child, (IPTR)(t_port_msg = TextObject,
                            MUIA_Text_Contents, (IPTR)"",
                            MUIA_Text_PreParse, (IPTR)"\33b",
                        End),
                    End),
                    Child, (IPTR)Label1(""),
                    Child, (IPTR)(HGroup,
                        Child, (IPTR)(cb_anon = MUI_MakeObject(MUIO_Checkmark, (IPTR)"An_onymous login")),
                        Child, (IPTR)LLabel1("An_onymous login"),
                        Child, (IPTR)HSpace(0),
                    End),
                    Child, (IPTR)Label2("User"), Child, (IPTR)s_user,
                    Child, (IPTR)Label2("Password"), Child, (IPTR)s_pass,
                    Child, (IPTR)(VGroup,
                        Child, (IPTR)Label2("Note"),
                        Child, (IPTR)VSpace(0),
                    End),
                    Child, (IPTR)note,
                    Child, (IPTR)Label2("Address"), Child, (IPTR)v_address,
                End),
                Child, (IPTR)(HGroup,
                    Child, (IPTR)(HGroup, MUIA_HorizWeight, 0,
                        Child, (IPTR)(b_save = SimpleButton("_Save")), End),
                    Child, (IPTR)HSpace(0),
                    Child, (IPTR)(HGroup, MUIA_HorizWeight, 0,
                        Child, (IPTR)(b_cancel = SimpleButton("_Cancel")), End),
                End),
            End),
        End),
    End;

    if (!app) {
        PutStr("could not create the application\n");
        rc = 20;
        goto out;
    }

    set(cb_anon, MUIA_CycleChain, 1);
    set(b_save, MUIA_CycleChain, 1);
    set(b_cancel, MUIA_CycleChain, 1);
    if (noinput)
        set(v_address, MUIA_CycleChain, 1);

    DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(b_cancel, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_CANCEL);
    DoMethod(b_save, MUIM_Notify, MUIA_Pressed, FALSE, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_SAVE);
    DoMethod(win, MUIM_Notify, MUIA_Window_ActiveObject, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_FOCUS);
    /* Return in the port field checks the number; Return in the other
       fields is only reported. In a window with several fields Return
       does not save. */
    DoMethod(s_port, MUIM_Notify, MUIA_String_Acknowledge, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_PORT_ACK);
    {
        Object *f[] = { s_name, s_host, s_user, s_pass };
        for (k = 0; k < 4; k++)
            DoMethod(f[k], MUIM_Notify, MUIA_String_Acknowledge, MUIV_EveryTime, (IPTR)app, 2,
                     MUIM_Application_ReturnID, ID_ACK);
    }
    /* The address follows Host and Port as the user types. */
    DoMethod(s_host, MUIM_Notify, MUIA_String_Contents, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_ADDRESS);
    DoMethod(s_port, MUIM_Notify, MUIA_String_Contents, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_ADDRESS);
    DoMethod(cb_anon, MUIM_Notify, MUIA_Selected, MUIV_EveryTime, (IPTR)app, 2,
             MUIM_Application_ReturnID, ID_ANON);

    set(win, MUIA_Window_ActiveObject, (IPTR)s_name);
    set(win, MUIA_Window_Open, TRUE);
    logline(better ? "start: BetterString" : "start: String");

    while (running) {
        IPTR id = DoMethod(app, MUIM_Application_NewInput, (IPTR)&sigs);
        switch (id) {
        case ID_FOCUS: {
            static char line[60];
            Object *a = NULL;
            get(win, MUIA_Window_ActiveObject, &a);
            snprintf(line, sizeof(line), "focus: %s", name_of(a));
            logline(line);
            break;
        }
        case ID_ACK: {
            static char line[60];
            Object *a = NULL;
            get(win, MUIA_Window_ActiveObject, &a);
            snprintf(line, sizeof(line), "return (active after: %s)", name_of(a));
            logline(line);
            break;
        }
        case ID_PORT_ACK:
            if (check_port())
                logline("port: accepted");
            break;
        case ID_ADDRESS:
            snprintf(addr, sizeof(addr), "ftp://%s:%s/", (char *)contents(s_host), (char *)contents(s_port));
            set(v_address, noinput ? MUIA_String_Contents : MUIA_Text_Contents, (IPTR)addr);
            break;
        case ID_ANON: {
            IPTR on = 0;
            get(cb_anon, MUIA_Selected, &on);
            set(s_user, MUIA_Disabled, on);
            set(s_pass, MUIA_Disabled, on);
            logline(on ? "anonymous: on" : "anonymous: off");
            break;
        }
        case ID_SAVE:
            if (check_port()) {
                static char line[400];
                snprintf(line, sizeof(line), "save: \"%s\" %s port %s user \"%s\" password %ld characters",
                         (char *)contents(s_name), (char *)contents(s_host), (char *)contents(s_port),
                         (char *)contents(s_user), (long)strlen((char *)contents(s_pass)));
                logline(line);
            }
            break;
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

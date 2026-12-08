#include <stdio.h>
#include <string.h>

#define BUFSIZE 80
#define PROMPT "PB> "

struct COMMAND
{
    char *name;
    int npar;

    union u
    {
        void (*fp0)();
        void (*fp1)(char*);
        void (*fp2)(char*, char*);
    } fp;
};
typedef struct COMMAND command_t;

void check(char *buffer);
void exec( command_t *cp, char *par1, char *par2 );

void add(char *name, char *phone);
void del(char *name);
void quit(void);
void help(void);

#define MAX_CONTACTS 100

struct CONTACT
{
    char name[BUFSIZE];
    char phone[BUFSIZE];
};

int isquit = 0;
static struct CONTACT contacts[MAX_CONTACTS];
static int ncontacts = 0;

static command_t commands[] = {
        {"add", 2, .fp.fp2 = add },
        {"del", 1, .fp.fp1 = del},
        {"help", 0, .fp.fp0 = help},
        {"quit", 0, .fp.fp0 = quit}
};
int npars = (sizeof(commands))/(sizeof(commands[0]));

int main(void)
{
    char buffer[BUFSIZE];

    while (!isquit && printf("%s", PROMPT), NULL != fgets( buffer, BUFSIZE, stdin ))
    {
        check(buffer);
    }
    
    return 0;
}

void check(char *buffer)
{
    char *comm = strtok(buffer, " \t\n");
    char *par1 = strtok(NULL, " \t\n");
    char *par2 = strtok(NULL, "\t\n");

    int npar = (NULL != par1) + (NULL != par2);
    if ( comm )
    {
        int icomm = -1;
        for (int i = 0; i < npars; ++i)
        {
            if (0 == strcmp( comm, commands[i].name ))
            {
                icomm = i;
                if ( npar == commands[i].npar )
                {
                    exec(&commands[i], par1, par2);
                }
                else
                {
                    fprintf( stderr, "Command %s requires %d parameter(s)\n", comm, commands[i].npar);
                }
                break;
            }
        }
        if ( -1 == icomm)
        {
            fprintf(stderr, "Bad command: %s\n", comm);
        }
    }
}

void exec( command_t *cp, char *par1, char *par2 )
{
    printf("exec: %s %s %s\n", cp->name, par1?par1:"", par2?par2:"");
    switch ( cp->npar )
    {
    case 0:
        cp->fp.fp0();
        break;
    case 1:
        cp->fp.fp1(par1);
        break;
    case 2:
        cp->fp.fp2(par1, par2);
        break;
    
    default:
        fprintf(stderr, "Only 0,1,2 parameter(s) implemented\n");
        break;
    }
    
}

void add(char *name, char *phone)
{
    for (int i = 0; i < ncontacts; ++i)
    {
        if (0 == strcmp(contacts[i].name, name))
        {
            snprintf(contacts[i].phone, BUFSIZE, "%s", phone);
            return;
        }
    }
    if (MAX_CONTACTS == ncontacts)
    {
        fprintf(stderr, "Contact list is full\n");
        return;
    }
    snprintf(contacts[ncontacts].name, BUFSIZE, "%s", name);
    snprintf(contacts[ncontacts].phone, BUFSIZE, "%s", phone);
    ++ncontacts;
}

void del(char *name)
{
    for (int i = 0; i < ncontacts; ++i)
    {
        if (0 == strcmp(contacts[i].name, name))
        {
            contacts[i] = contacts[--ncontacts];
            return;
        }
    }
    fprintf(stderr, "No contact named %s\n", name);
}

void quit(void)
{
    printf("Exiting..\n");
    isquit = 1;
}

void help(void)
{
    for (int i = 0; i < npars; ++i)
    {
        int n = commands[i].npar;
        printf( "%s %s %s\n", commands[i].name, n>0? "NAME":"", n>1?"PHONE":"");
    }
}
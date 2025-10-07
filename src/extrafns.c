#include "headers.h"#include "headers.h"



// Convert integer to string utility functionint numofcommands(char* str){

char* converttostring(int num) {    char temp[strlen(str)+1];

    char* ret = (char*)malloc(sizeof(char) * 20);    for (int i = 0; i < strlen(str); i++){

    sprintf(ret, "%d", num);        temp[i]=str[i];

    return ret;    }

}    temp[strlen(str)]='\0';

    char* token=strtok(temp,"&");

// Basic utility for counting commands separated by '&'    int num=0;

int numofcommands(char* str) {    while (token!=NULL){

    char temp[strlen(str)+1];        num++;

    for (int i = 0; i < strlen(str); i++) {        token=strtok(NULL,"&");

        temp[i] = str[i];    }

    }    return num;

    temp[strlen(str)] = '\0';}

    char* token = strtok(temp, "&");

    int num = 0;char** seperateands(char* str){

    while (token != NULL) {    int val=numofcommands(str);

        num++;    char** retcommands=(char**)malloc(sizeof(char*)*(val));

        token = strtok(NULL, "&");    char* token=strtok(str,"&");

    }    int i=0;

    return num;    while (token!=NULL)

}    {

        retcommands[i++]=token;

// Separate commands by '&' delimiter        token=strtok(NULL,"&");

char** seperateands(char* str) {    }

    int val = numofcommands(str);    return retcommands;

    char** retcommands = (char**)malloc(sizeof(char*) * (val));}

    char* token = strtok(str, "&");

    int i = 0;int removespacesandtabs(char** comds,int num){

    while (token != NULL) {    int isexit=-1;

        retcommands[i++] = token;    for (int cn = 0; cn < num; cn++) // cn is command no.

        token = strtok(NULL, "&");    {

    }        int val=strlen(comds[cn]);

    return retcommands;        int i=0;

}        while ((i<val)&&(comds[cn][i] == ' ' || comds[cn][i] == '\t')) {

            i++;

// Remove leading and trailing spaces and tabs from commands        }

int removespacesandtabs(char** comds, int num) {        int j=strlen(comds[cn])-1;

    int isexit = -1;        while ((j>=0)&&(comds[cn][j]==' '|| comds[cn][j]=='\t')){

    for (int cn = 0; cn < num; cn++) {            j--;

        int val = strlen(comds[cn]);        }

        int i = 0;

        while ((i < val) && (comds[cn][i] == ' ' || comds[cn][i] == '\t')) {        if(i<=j){

            i++;            char* finalstr=(char*)malloc(sizeof(char)*(j-i+2));

        }            for (int k = i; k <= j; k++){

        int j = strlen(comds[cn]) - 1;                finalstr[k-i]=comds[cn][k];

        while ((j >= 0) && (comds[cn][j] == ' ' || comds[cn][j] == '\t')) {            }

            j--;            finalstr[j-i+1]='\0';

        }            comds[cn]=finalstr;

            if(strcmp(finalstr,"exit")==0){

        if(i <= j) {                isexit=cn;

            char* finalstr = (char*)malloc(sizeof(char) * (j - i + 2));            }

            for (int k = i; k <= j; k++) {        }   

                finalstr[k - i] = comds[cn][k];    }    

            }    return isexit;

            finalstr[j - i + 1] = '\0';}

            comds[cn] = finalstr;

            if(strcmp(finalstr, "exit") == 0) {// a & b& c& d

                isexit = cn;// fork ()

            }// 2 proc

        }   // child execute

    }    // parent store pid

    return isexit;

}
void combinedexecute(char* str,int bg,struct allprocesses* procarr,int* numprocess,struct allprocesses* procarract,int* numprocessact,char* prevdir,char* homedir){
        if (strstr(str,"warp")){               
            warp(str,prevdir,homedir);
        }
        else if(strlen(str)>=4&&strstr(str,"peek")){
            peek(str,prevdir,homedir);
        }    
        else if(strlen(str)>=4&&strstr(str,"seek")){
            seek(str,prevdir,homedir);
        }
        else if(strstr(str,"where")==str){
            where(str);
        }
        else if(strcmp(str,"time")==0 || strstr(str,"time ")==str){
            time_cmd(str);
        }
        else if(strcmp(str,"date")==0 || strstr(str,"date ")==str){
            date_cmd(str);
        }
        else if(strcmp(str,"me")==0 || strstr(str,"me ")==str){
            me_cmd(str);
        }
        else if(strcmp(str,"help")==0 || strstr(str,"help ")==str){
            help_cmd(str);
        }
        else if(strstr(str,"pastevents")!=NULL){
            executepastevents(str,homedir,prevdir,procarr,numprocess,procarract,numprocessact);
        }
        else if(strstr(str,"proclore")!=NULL){
            proclore(str);
        }
        else if(strcmp(str,"activities")==0){
            // printf("inside");
            activities(str,procarract,numprocessact);
        }
        else if(strstr(str,"ping")){
            ping(str,procarract,numprocessact);
        }
        else if( strstr(str,"fg")||strstr(str,"bg")){
            fgbg(str,procarract,numprocessact);
        }
        else if(strstr(str,"iMan")){
            printmanpage(str);
        }
        else if(strstr(str,"neonate")){
            neonate(str);
        }
        // if not then execute the process using execvp but send flag of being background as 0
        else{
            executeprocess(str,bg,procarr,numprocess,procarract,numprocessact);
            // executeprocess(str,0,procarr,&numprocess,procarract,&numprocessact);
        }
}

void executeprocess(char* str,int bg,struct allprocesses* procarr,int* numprocess,struct allprocesses* procarract,int* numprocessact){

    int status;
    
    char newstr[1024];
    strcpy(newstr,str);
    
    char* commands[1024];
    int k=0;
    char *token = strtok(newstr, " <>\t");
    while (token!=NULL){
        commands[k]=(char*)malloc(sizeof(char)*(strlen(token)+10));
        strcpy(commands[k],token);
        k++;
        token=strtok(NULL," <>\t");
    }
    commands[k]=NULL;
    int pid=fork();
    if(pid==0){
            fflush(stdout);
            // if(strstr(str,"sed")){
            //     char* cmd[2];
            //     cmd[0]=str;
            //     cmd[1]=NULL;
            //     execvp(cmd[0],cmd);
            //     perror("execvp");
            //     exit(EXIT_FAILURE);
            // }else{
            // printf("%s\n",str);
            // char* cmd[2];
            // cmd[0]="sh";
            // cmd[1]="-c"; 
            setpgid(0,0);
            // cmd[0]=str;
            // cmd[1]=NULL;
            // if(commands[0]=="sed"){

            // }else{
                execvp(commands[0],commands);
                perror("execvp");
                exit(EXIT_FAILURE);
            // }
    }
    else if(pid>0){
        if(!bg){
            // wait since this is a foreground process

            fgpid=pid;

            char* tempid=converttostring(pid);
            strcpy(procarr[(*numprocessact)].procname,str);

            strcpy(procarr[(*numprocessact)].procid,tempid);
            (*numprocessact)++;
            while(1){
                
                int status2;
                int rr=waitpid(pid,&status2,WUNTRACED);
                if(WIFSTOPPED(status2)){
                    procarr[(*numprocess)].flag=0;
                    strcpy(procarr[(*numprocess)].procname,str);
                    strcpy(procarract[(*numprocessact)].procname,str);
                    strcpy(procarr[(*numprocess)].procid,tempid);
                    strcpy(procarract[(*numprocessact)].procid,tempid);
                    (*numprocess)++;
                    (*numprocessact)++;
                    break;
                }
                if(rr>0 || WIFEXITED(status2)){
                    break;
                }
            }
        }
        else{
            printf("%d\n",pid);            //getpid();
            // arr[(*idx)++]=pid;
            char* tempid=converttostring(pid);

            procarr[(*numprocess)].flag=0;
            strcpy(procarr[(*numprocess)].procname,str);
            strcpy(procarract[(*numprocessact)].procname,str);
            strcpy(procarr[(*numprocess)].procid,tempid);
            strcpy(procarract[(*numprocessact)].procid,tempid);
            (*numprocess)++;
            (*numprocessact)++;
        }
        
    }
}


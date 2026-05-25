#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

void send(int b,int w,int t){
	int i;
    printf("Sending: ");
    for( i=b;i<b+w && i<t;i++){
        printf("%d ",i);
        sleep(1);
    }
    printf("\n");
}

int ack(int b,int w,int t){
    int a;
    if(rand()%2){
        a=b+(rand()%(w-1)+1);
        printf("ACK till %d, Resend from %d\n",a,a);
    } else {
        a=b+w;
        if(a>t) a=t;
        printf("ACK till %d\n",a);
    }
    return a;
}

int main(){
    int t,w,b=0;

    printf("Total Frames: ");
    scanf("%d",&t);

    printf("Window Size: ");
    scanf("%d",&w);

    while(b<t){
        send(b,w,t);
        b=ack(b,w,t);
    }

    printf("Transmission Complete\n");
    return 0;
}

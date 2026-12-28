#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#define MAX 100
int main()
{
	int n,i;
	int readyqueue[MAX];
	int front=0,rear=-1;
	int Rfront=0,Rrear=-1;
	int at[20],bt[20],ct[20],tat[20],wt[20],rt[20];
	float avg_tat=0,avg_wt=0;
	int q;
	printf("Enter the number of processes:");
	scanf("%d",&n);
	printf("Enter the AT and BT of processes:");
	for(i=0;i<n;i++)
	{
		printf("\nP%d : ",i+1);
		scanf("%d%d",&at[i],&bt[i]);
		rt[i] = bt[i];
	}
	printf("Enter the time quantum for each processes:");
	scanf("%d",&q);
	int completed = 0;
	int time=0;
	int visited[MAX]={0};
	while(completed < n)
	{
		for(i=0;i<n;i++)
		{
			if(!visited[i] && at[i]<=time)
			{
				readyqueue[++rear] = i;
				visited[i] = 1;
			}
		}
		if(front > rear)
		{
			time ++;
			continue;
		}
		int idx = readyqueue[front++];
		int execTime;
		if(rt[idx]>q)
		{
			execTime = q;
		}
		else
		{
			execTime = rt[idx];
		}
		printf("\nTime %d -> %d:P%d Running",time,time + execTime,idx+1);
		time += execTime;
		rt[idx] -= execTime;

		for(i=0;i<n;i++)
		{
			if(!visited[i] && at[i] <=time)
			{
				readyqueue[++rear]=i;
				visited[i]=1;
			}
		}
		if(rt[idx]==0)
		{
			ct[idx] = time;
			completed ++;
			printf("(Completed)");
		}
		else
		{
			readyqueue[++rear]=idx;
		}
		printf("\nReady Queue:");
		if(front > rear)
		{
			printf("Empty");
		}
		else
		{
			for(i=front;i<=rear;i++)
			{
				printf("P%d ",readyqueue[i]+1);
			}
		}
		printf("\n");
	}
	printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
	for(i=0;i<n;i++)
	{
		tat[i] = ct[i] - at[i];
		avg_tat += tat[i];
		wt[i] = tat[i] - bt[i];
		avg_wt += wt[i];

		printf("P%d\t%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],ct[i],tat[i],wt[i]);
	}
	printf("Average of TAT = %.2f\n",avg_tat/n);
	printf("Average of WT = %.2f\n",avg_wt/n);
}




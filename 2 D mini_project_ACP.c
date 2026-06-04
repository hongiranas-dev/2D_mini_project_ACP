gcc --version#include <stdio.h>
#include <string.h>
#include <math.h>

#define ROWS 40
#define COLS 80
#define MAX_SHAPES 100
#define MAX_HISTORY 50

typedef enum { LINE=1, RECTANGLE, CIRCLE, TRIANGLE } ShapeType;

typedef struct {
    int id;
    int active;
    ShapeType type;
    int x1,y1,x2,y2;
    int radius;
    char ch;
} Shape;

//day 2
char canvas[ROWS][COLS];
Shape shapes[MAX_SHAPES];
int shapeCount = 0;
int nextId = 1;

Shape history[MAX_HISTORY][MAX_SHAPES];
int historyCount[MAX_HISTORY];
int histTop = -1;
int currentState = -1;

void initCanvas() {
    for(int i=0;i<ROWS;i++)
        for(int j=0;j<COLS;j++)
            canvas[i][j]='_';
}

void plot(int x,int y,char ch){
    if(x>=0 && x<ROWS && y>=0 && y<COLS)
        canvas[x][y]=ch;
}

void drawLineCanvas(int x1,int y1,int x2,int y2,char ch){
    int dx=abs(x2-x1), dy=abs(y2-y1);
    int sx=x1<x2?1:-1;
    int sy=y1<y2?1:-1;
    int err=dx-dy;

    while(1){
        plot(x1,y1,ch);
        if(x1==x2 && y1==y2) break;
        int e2=2*err;
        if(e2>-dy){ err-=dy; x1+=sx; }
        if(e2<dx){ err+=dx; y1+=sy; }
    }
}

void drawRectangleCanvas(int x,int y,int w,int h,char ch){
    for(int i=x;i<x+h;i++)
        for(int j=y;j<y+w;j++)
            plot(i,j,ch);
}

void drawCircleCanvas(int cx,int cy,int r,char ch){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            int dx=i-cx, dy=j-cy;
            if(dx*dx+dy*dy<=r*r)
                plot(i,j,ch);
        }
    }
}

void drawTriangleCanvas(int x,int y,int h,char ch){
    for(int i=0;i<h;i++)
        for(int j=0;j<=i;j++)
            plot(x+i,y+j,ch);
}

void saveState(){
    if(currentState < MAX_HISTORY-1){
        currentState++;
        histTop=currentState;
        historyCount[currentState]=shapeCount;
        memcpy(history[currentState], shapes, sizeof(shapes));
    }
}

//day 3
void restoreState(int idx){
    shapeCount=historyCount[idx];
    memcpy(shapes, history[idx], sizeof(shapes));
}

void redraw(){
    initCanvas();

    for(int i=0;i<shapeCount;i++){
        if(!shapes[i].active) continue;

        Shape s=shapes[i];

        switch(s.type){
            case LINE:
                drawLineCanvas(s.x1,s.y1,s.x2,s.y2,s.ch);
                break;

            case RECTANGLE:
                drawRectangleCanvas(s.x1,s.y1,s.x2,s.y2,s.ch);
                break;

            case CIRCLE:
                drawCircleCanvas(s.x1,s.y1,s.radius,s.ch);
                break;

            case TRIANGLE:
                drawTriangleCanvas(s.x1,s.y1,s.x2,s.ch);
                break;
        }
    }
}

void displayCanvas(){
    redraw();
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++)
            printf("%c",canvas[i][j]);
        printf("\n");
    }
}

void listObjects(){
    printf("\nID\tTYPE\n");
    for(int i=0;i<shapeCount;i++){
        if(!shapes[i].active) continue;

        printf("%d\t",shapes[i].id);

        switch(shapes[i].type){
            case LINE: printf("LINE"); break;
            case RECTANGLE: printf("RECTANGLE"); break;
            case CIRCLE: printf("CIRCLE"); break;
            case TRIANGLE: printf("TRIANGLE"); break;
        }
        printf("\n");
    }
}

//day 4

int findShape(int id){
    for(int i=0;i<shapeCount;i++)
        if(shapes[i].id==id && shapes[i].active)
            return i;
    return -1;
}

void saveToFile(){
    FILE *fp=fopen("canvas_save.txt","w");
    if(!fp) return;

    fprintf(fp,"%d\n",shapeCount);

    for(int i=0;i<shapeCount;i++)
        fwrite(&shapes[i],sizeof(Shape),1,fp);

    fclose(fp);
}

void loadFromFile(){
    FILE *fp=fopen("canvas_save.txt","r");
    if(!fp) return;

    fscanf(fp,"%d",&shapeCount);

    for(int i=0;i<shapeCount;i++)
        fread(&shapes[i],sizeof(Shape),1,fp);

    fclose(fp);
}

int main(){
    initCanvas();

    int choice;

    while(1){
        printf("\n--- 2D Graphics Editor ---\n");
        printf("1.Draw Line\n");
        printf("2.Draw Rectangle\n");
        printf("3.Draw Circle\n");
        printf("4.Draw Triangle\n");
        printf("5.Delete Object\n");
        printf("6.Modify Object\n");
        printf("7.Pan Object\n");
        printf("8.Scale Object\n");
        printf("9.Undo\n");
        printf("10.Redo\n");
        printf("11.Display Canvas\n");
        printf("12.List Objects\n");
        printf("13.Save\n");
        printf("14.Load\n");
        printf("15.Exit\n");

        scanf("%d",&choice);

        if(choice>=1 && choice<=8) saveState();

        if(choice==1){
            Shape s={0};
            s.id=nextId++;
            s.active=1;
            s.type=LINE;
            s.ch='*';
            printf("x1 y1 x2 y2: ");
            scanf("%d%d%d%d",&s.x1,&s.y1,&s.x2,&s.y2);
            shapes[shapeCount++]=s;
        }

        else if(choice==2){
            Shape s={0};
            s.id=nextId++;
            s.active=1;
            s.type=RECTANGLE;
            s.ch='*';
            printf("x y width height: ");
            scanf("%d%d%d%d",&s.x1,&s.y1,&s.x2,&s.y2);
            shapes[shapeCount++]=s;
        }

        else if(choice==3){
            Shape s={0};
            s.id=nextId++;
            s.active=1;
            s.type=CIRCLE;
            s.ch='*';
            printf("centerX centerY radius: ");
            scanf("%d%d%d",&s.x1,&s.y1,&s.radius);
            shapes[shapeCount++]=s;
        }

        else if(choice==4){
            Shape s={0};
            s.id=nextId++;
             s.active=1;
            s.type=RECTANGLE;
            s.ch='*';
            printf("x y width height: ");
            scanf("%d%d%d%d",&s.x1,&s.y1,&s.x2,&s.y2);
            shapes[shapeCount++]=s;
        }

        else if(choice==3){
            Shape s={0};
            s.id=nextId++;
            s.active=1;
            s.type=CIRCLE;
            s.ch='*';
            printf("centerX centerY radius: ");
            scanf("%d%d%d",&s.x1,&s.y1,&s.radius);
            shapes[shapeCount++]=s;
        }

        else if(choice==4){
            Shape s={0};
            s.id=nextId++;
            s.active=1;
            s.type=TRIANGLE;
            s.ch='*';
            printf("x y height: ");
            scanf("%d%d%d",&s.x1,&s.y1,&s.x2);
            shapes[shapeCount++]=s;
        }

        else if(choice==5){
            int id;
            printf("ID: ");
            scanf("%d",&id);
            int idx=findShape(id);
            if(idx!=-1) shapes[idx].active=0;
        }

        else if(choice==6){
            int id;
            printf("ID: ");
            scanf("%d",&id);
            int idx=findShape(id);

            if(idx!=-1){
                printf("New x1 y1: ");
                scanf("%d%d",&shapes[idx].x1,&shapes[idx].y1);
            }
        }
//day 5
        else if(choice==7){
            int id,dx,dy;
            printf("ID dx dy: ");
            scanf("%d%d%d",&id,&dx,&dy);

            int idx=findShape(id);
            if(idx!=-1){
                shapes[idx].x1+=dx;
                shapes[idx].y1+=dy;
                shapes[idx].x2+=dx;
                shapes[idx].y2+=dy;
            }
        }

        else if(choice==8){
            int id,f;
            printf("ID scaleFactor: ");
            scanf("%d%d",&id,&f);

            int idx=findShape(id);
            if(idx!=-1){
                shapes[idx].x2*=f;
                shapes[idx].y2*=f;
                shapes[idx].radius*=f;
            }
        }

        else if(choice==9){
            if(currentState>=0){
                restoreState(currentState);
                currentState--;
            }
        }

        else if(choice==10){
            if(currentState+1<=histTop){
                currentState++;
                restoreState(currentState);
            }
        }

        else if(choice==11){
            displayCanvas();
        }

        else if(choice==12){
            listObjects();
        }

        else if(choice==13){
            saveToFile();
        }

        else if(choice==14){
            loadFromFile();
        }

        else if(choice==15){
            break;
        }
    }

    return 0;
}




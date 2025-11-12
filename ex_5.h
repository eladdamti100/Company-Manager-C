/************************
 * Elad Damti
 * 324168574
 * ex_5
 ************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef UNTITLED_EX_5_H
#define UNTITLED_EX_5_H
#define MAX_WORKERS 50
#define MAX_PROJECTS 100
#define TRUE 1
#define NAME_ALREADY_EXIST 0
#define NO_OPEN_SPACE 2
#define VALID_NAME 1
#define WORKERS_IN_ONE_PROJECT 4
#define JOIN_COPMANY 1
#define OPEN_PROJECT 2
#define JOIN_AN_EXIST_PROJECT 3
#define DISPLAY_PROJECTS 4
#define DISPLAY_WORKERS 5
#define WORK_ON_EXIST_PROJECT 6
#define LEAVE_COMPANY 7
#define EXIT 8
#define NO_WORKERS 0
#define NO_PROJECTS 0
#define NO_FEATURES 0
#define EXTRA_SPACE 2
#define SAME_NAME 0
#define FIRST_INDEX -1
typedef struct Worker Worker;
typedef struct FeatureNode FeatureNode;
typedef struct Project Project;

struct Worker
{
    char *name;
    Project **projects;
    int projectCount;
};

struct FeatureNode
{
    char *feature;
    struct FeatureNode *next;
};

struct Project
{
    char *name;
    Worker **workers;
    int workerCount;
    FeatureNode *features;
};
void clearInputBuffer(void);
void menu(void);
char *getChars(void);
int isWorkerNameExists(Worker *workers[], int workerCount, const char *name);
int isProjectNameExists(Project *projects[], int projectCount, const char *name);
int isFeatureExists(FeatureNode *head, const char *featureName);
void joinCompany(Worker *workers[], int *workerCount);
void openNewProject(Worker *workers[], int workerCount, Project *projects[], int *projectCount);
void workerJoinsProject(Worker *workers[], int workerCount, Project *projects[], int projectCount);
void addWorkerToProject(Worker *worker, Project *project);
void displayWorkers(Worker *workers[], int workerCount);
void displayProjects(Worker *worker);
void displayAllProjects(Project *projects[], int projectCount, int option);
void displayAllWorkers(Worker *workers[], int workerCount);
void workOnProject(Worker *workers[], int workerCount, int projectCount);
void addFeatureToProject(Project *project);
void removeFeatureFromProject(Project *project);
void leaveCompany(Worker *workers[], int *workerCount, Project *projects[], int *projectCount);
void freeProject(Project *project);
void freeFeatures(FeatureNode *head);
void freeWorker(Worker *worker);
void freeAllAllocations(Worker *workers[], int workerCount, Project *projects[], int projectCount);

#endif //UNTITLED_EX_5_H

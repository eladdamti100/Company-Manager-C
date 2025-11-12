/************************
 * Elad Damti
 * 324168574
 * ex_5
 ************************/

#include "ex_5.h"

// Function to display the menu
void menu()
{
    // Display the tasks
    printf("Welcome!\n");
    printf("Please select the desired option:\n");
    printf("1. Join the company\n");
    printf("2. Open a new project\n");
    printf("3. Join an existing project\n");
    printf("4. See what projects are in work\n");
    printf("5. See which people are in what projects\n");
    printf("6. Work on existing project\n");
    printf("7. Leave the company\n");
    printf("8. Exit\n");
}

void clearInputBuffer(){
    scanf("%*[^\n]");
    scanf("%*c");
}
// Function to dynamically read characters until newline character

char* getChars(void)
{
    clearInputBuffer();
    // Allocate memory for a single character
    char * result = (char*)malloc(sizeof(char));
    if (result == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    char c;
    int i = 1;
    // Added a space before %c to consume whitespace characters
    scanf(" %c", &c);
    // Continue until newline or carriage return
    while (c != '\n' && c != '\r') {
        char *temp = (char *)realloc(result, (sizeof(char) * i) + EXTRA_SPACE);
        if (temp == NULL){
            printf("Memory reallocation failed.\n");
            free(result); // Freeing original memory before exiting
            exit(1);
        }
        result = temp;
        result[i - 1] = c;
        scanf("%c", &c);
        i++;
    }

    result[i - 1] = '\0';
    return result;
}

// Function to check if a worker name already exists
int isWorkerNameExists(Worker *workers[], int workerCount, const char *name)
{
    // Check if maximum workers reached
    if(workerCount >= MAX_WORKERS)
    {
        // Return error
        return NO_OPEN_SPACE;
    }
    // Iterate through existing workers
    for(int i = 0; i < workerCount; i++)
    {
        // Compare worker names
        if(strcmp(workers[i]->name, name) == SAME_NAME)
        {
            // Return error code if name already exists
            return NAME_ALREADY_EXIST;
        }
    }
    // Return valid name status
    return VALID_NAME;
}

// Function to add a new worker to the company
void joinCompany(Worker *workers[], int *workerCount)
{
    printf("Enter the name of the new worker: ");
    // Read the name of the new worker
    char *name = getChars();
    // Check if there is space for a new worker
    if((isWorkerNameExists(workers, *workerCount, name) == NO_OPEN_SPACE))
    {
        // Print error message
        printf("NO_OPEN_SPACE\n");
        // Free allocated memory for name
        free(name);
        return;
    }
    // Check if worker name already exists
    if(isWorkerNameExists(workers, *workerCount, name) == NAME_ALREADY_EXIST)
    {
        printf("A worker with this name already exists.\n");
        printf("There is not enough space in this company for both of us\n");
        // Free allocated memory for name
        free(name);
        return;
    }
    // Increment worker count
    (*workerCount)++;
    // Allocate memory for new worker
    Worker *worker = (Worker*)malloc(sizeof(Worker));
    if(worker == NULL){
        printf("Memory allocation failed.\n");
        // Free allocated memory for name
        free(name);
        exit(1);
    }
    // Allocate memory for the name string and copy the content
    worker->name = (char*)malloc(strlen(name) + 1);
    if(worker->name == NULL){
        printf("Memory allocation failed.\n");
        // Free allocated memory for name
        free(name);
        // Free allocated memory for worker
        free(worker);
        exit(1);
    }
    strcpy(worker->name, name);
    // Free allocated memory for name (temporary buffer)
    free(name);
    // Initialize project count
    worker->projectCount = 0;
    // Allocate memory for projects array
    worker->projects = (Project**)malloc(sizeof(Project*));
    if (worker->projects == NULL) {
        printf("Memory allocation failed.\n");
        // Free allocated memory for name
        free(worker->name);
        // Free allocated memory for worker
        free(worker);
        exit(1);
    }
    // Initialize projects array
    worker->projects[0] = NULL;
    // Add new worker to array
    workers[*workerCount - 1] = worker;
}

// Function to display all workers in the company
void displayAllWorkers(Worker *workers[], int workerCount){
    for(int i=0;i<workerCount;i++){
        printf("%d. %s",i+1,workers[i]->name);
        printf("\n");
    }

}

// Function to check if a project name already exists
int isProjectNameExists(Project *projects[], int projectCount, const char *name){
    // Check if maximum projects reached
    if(projectCount >= MAX_WORKERS)
    {
        // Return error
        return NO_OPEN_SPACE;
    }
    // Iterate through existing projects
    for(int i = 0; i < projectCount; i++)
    {
        // Compare project names
        if(strcmp(projects[i]->name, name) == SAME_NAME)
        {
            // Return error code if name already exists
            return NAME_ALREADY_EXIST;
        }
    }
    // Return valid name status
    return VALID_NAME;
}

// Function to add a worker to a project
void addWorkerToProject(Worker *worker, Project *project) {
    // Check if project over than 4 workers
    if (project->workerCount >= WORKERS_IN_ONE_PROJECT) {
        printf("Project is full.\n");
        return;
    }

    // Add worker to project
    project->workers[project->workerCount] = worker;
    project->workerCount++;

    // Reallocate memory for worker's projects array
    Project **temp = (Project**)realloc(worker->projects, sizeof(Project*) * (worker->projectCount + 1));
    if (temp == NULL) {
        printf("Memory reallocation failed.\n");
        free(worker->projects); // Freeing original memory before exiting
        exit(1);
    }
    worker->projects = temp;

    // Add project to worker
    worker->projects[worker->projectCount] = project;
    worker->projectCount++;
}

// Function to open a new project
void openNewProject(Worker *workers[], int workerCount, Project *projects[], int *projectCount){
    if(workerCount == NO_WORKERS){
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }

    printf("Who are you? Choose a number: \n");
    // Display all workers for selection
    displayAllWorkers(workers, workerCount);
    int workerNumber;
    printf("Enter your choice: ");
    scanf("%d", &workerNumber);
    // Check if worker number is valid
    if(workerNumber <= NO_WORKERS || workerNumber > workerCount) {
        printf("Invalid worker number.\n");
        return;
    }

    printf("Enter the name of the new project: ");
    char *name = getChars();
    if(isProjectNameExists(projects, *projectCount, name) == NO_OPEN_SPACE)
    {
        printf("NO_OPEN_SPACE\n");
        free(name);
        return;
    }
    if(isProjectNameExists(projects, *projectCount, name) == NAME_ALREADY_EXIST) {
        printf("A project with this name already exists.\n");
        printf("Better be more creative\n");
        free(name);
        return;
    }
    // Allocate memory for new project
    projects[*projectCount] = (Project*)malloc(sizeof(Project));
    if(projects[*projectCount] == NULL){
        printf("Memory allocation failed.\n");
        free(name);
        return;
    }

    // Allocate memory for project name and copy it
    projects[*projectCount]->name = (char *)malloc(strlen(name) + 1);
    if(projects[*projectCount]->name == NULL) {
        printf("Memory allocation failed.\n");
        free(projects[*projectCount]);
        free(name);
        return;
    }
    strcpy(projects[*projectCount]->name, name);
    free(name);

    // Allocate memory for workers array in the project
    projects[*projectCount]->workers = (Worker **)malloc(sizeof(Worker*) * WORKERS_IN_ONE_PROJECT);
    if(projects[*projectCount]->workers == NULL){//todo
        printf("Memory allocation failed.\n");
        free(projects[*projectCount]->name);
        free(projects[*projectCount]);
        return;
    }

    // Initialize project properties
    projects[*projectCount]->workerCount = 0;
    projects[*projectCount]->features = NULL;

    // Add the worker to the project
    addWorkerToProject(workers[workerNumber - 1], projects[*projectCount]);
    (*projectCount)++;

}

// Function to display all projects
void displayAllProjects(Project *projects[], int projectCount, int option) {
    if (projectCount == NO_PROJECTS) {
        printf("There are no projects to display.\n");
        return;
    }
    if (option == JOIN_AN_EXIST_PROJECT) {
        for (int i = 0; i < projectCount; i++) {
            printf("%d. %s (Workers: %d)\n", i + 1, projects[i]->name,projects[i]->workerCount);
        }
    }


    if (option == DISPLAY_PROJECTS) {
        for (int i = 0; i < projectCount; i++) {
            printf("Project: %s\n", projects[i]->name);
            printf("  Workers in this project:\n");
            for (int j = 0; j < projects[i]->workerCount; j++) {
                printf("    - %s\n", projects[i]->workers[j]->name);
            }
            printf("  Features of the project:\n");
            FeatureNode *currentFeature = projects[i]->features;
            if (currentFeature == NULL) {
                printf("    No features\n");
            }
            while (currentFeature != NULL) {
                printf("    - %s\n", currentFeature->feature);
                currentFeature = currentFeature->next;
            }
        }
        printf("\n");

    }
}

// Function for a worker to join a project
void workerJoinsProject(Worker *workers[], int workerCount, Project *projects[], int projectCount) {
        if (workerCount == NO_WORKERS) {
            printf("There are no workers in the company yet, please join the company first.\n");
            return;
        }
        if (projectCount == NO_PROJECTS) {
            printf("There are no projects in the company yet, please create one first.\n");
            return;
        }
        printf("Select a worker to join a project: \n");
        // Display available workers
        displayAllWorkers(workers, workerCount);
        int workerNumber;
        printf("Enter the worker's number: ");
        scanf("%d", &workerNumber);
        if (workerNumber <= NO_WORKERS || workerNumber > workerCount) {
            printf("Invalid worker selection");
            return;
        }
        printf("Select a project to join: \n");
        // Display available projects
        displayAllProjects(projects, projectCount, JOIN_AN_EXIST_PROJECT);
        int projectNumber;
        printf("Enter the project's number: ");
        scanf("%d", &projectNumber);
        if (projectNumber <= NO_PROJECTS || projectNumber > projectCount) {
            printf("Invalid project selection\n");
            return;
        }
        // Check if worker is already part of the project
        for (int i = 0; i < projects[projectNumber - 1]->workerCount; i++) {
            if (strcmp(projects[projectNumber - 1]->workers[i]->name, workers[workerNumber - 1]->name) == SAME_NAME) {
                printf("This worker is already part of the project '%s'.\n", projects[projectNumber - 1]->name);
                return;
            }
        }
        // Add worker to project
        addWorkerToProject(workers[workerNumber - 1], projects[projectNumber - 1]);
    }

// Function to display projects a worker is involved in
void displayProjects(Worker *worker) {
        for (int j = 0; j < worker->projectCount; j++) {
            if (worker->projects[j] != NULL) {
                printf("%d. %s\n", j + 1, worker->projects[j]->name);
            } else {
                printf("Error: NULL project encountered.\n");
            }
        }
    }

// Function to display information about all workers
void displayWorkers(Worker *workers[], int workerCount) {
    if (workerCount == NO_WORKERS) {
        printf("There are no workers to display.\n");
        return;
    }
        for (int i = 0; i < workerCount; i++) {
            printf("Worker: %s\n", workers[i]->name);
            if (workers[i]->projectCount == 0) {
                printf("   Not involved in any projects.\n\n");
                continue;
            }
            printf("  Projects this worker is involved in:\n");
            for (int j = 0; j < workers[i]->projectCount; j++) {
                printf("   - %s\n", workers[i]->projects[j]->name);
            }
            printf("\n");
        }
    }

// Function to allow a worker to work on a project
void workOnProject(Worker *workers[], int workerCount, int projectCount) {
    if (workerCount == NO_WORKERS) {
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }
    if (projectCount == NO_PROJECTS) {
        printf("There are no projects in the company yet, please create a project first.\n");
        return;
    }
    printf("Select a worker: \n");
    // Display available workers
    displayAllWorkers(workers, workerCount);
    int workerNumber;
    printf("Enter the worker's number: ");
    scanf("%d", &workerNumber);
    if (workerNumber <= NO_WORKERS || workerNumber > workerCount) {
        printf("Invalid worker selection\n");
        return;
    }
    if (workers[workerNumber - 1]->projectCount == 0) {
        printf("This worker is not involved in any projects\n");
        return;
    }

    Worker* selectedWorker = workers[workerNumber - 1];
    printf("Select a project: \n");
    // Display projects the selected worker is involved in
    displayProjects((Worker *) workers[workerNumber - 1]);
    int projectNumber;
    printf("Enter the project number: ");
    scanf("%d", &projectNumber);
    if (projectNumber <= NO_PROJECTS || projectNumber > workers[workerNumber - 1]->projectCount) {
        printf("Invalid project selection\n");
        return;
    }
    Project* selectedProject = selectedWorker->projects[projectNumber - 1];
    // Allocate memory for user's choice (add/remove)
    char *choice = (char *) malloc(sizeof(char) * 10);
    if (choice == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    printf("Do you want to add or remove a feature? (add/remove): ");
    // Read user's choice
    scanf("%s", choice);

    if (strcmp(choice, "add") == SAME_NAME) {
        // Add feature logic
        addFeatureToProject(selectedProject);
    } else if (strcmp(choice, "remove") == SAME_NAME) {
        // Remove feature logic
        removeFeatureFromProject(selectedProject);
    } else {
        printf("don't tell me what to do\n");
        printf("Invalid choice.\n");
        free(choice);
        return;
    }
    // Free dynamically allocated memory
    free(choice);
}

// Function to check if a feature already exists in a project
int isFeatureExists(FeatureNode *head, const char *featureName){
    // Start from the head of the list
    FeatureNode *currentFeature = head;
    while (currentFeature != NULL) {
        if (strcmp(currentFeature->feature, featureName) == SAME_NAME) {
            // Feature name already exists
            return NAME_ALREADY_EXIST;
        }
        // Move to the next node
        currentFeature = currentFeature->next;
    }
    // Feature name does not exist
    return VALID_NAME;
}

// Function to add a new feature to a project
void addFeatureToProject(Project *project) {
    // Allocate memory for the new FeatureNode
    FeatureNode *newFeature = (FeatureNode *) malloc(sizeof(FeatureNode));
    if (newFeature == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    // Initialize the new FeatureNode
    newFeature->next = NULL;
    printf("Enter the new feature: ");

    char *featureName = getChars();
    // Check if feature already exists
    if(isFeatureExists(project->features,featureName) == NAME_ALREADY_EXIST)
    {
        printf("A feature with this name already exists.\n");
        free(featureName);
        free(newFeature);
        return;
    }
    // Assuming getChars() returns a char*
    // Allocate memory for the feature name and copy it
    newFeature->feature = (char *) malloc(strlen(featureName) + 1);
    if (newFeature->feature == NULL) {
        printf("Memory allocation failed\n");
        free(newFeature);
        free(featureName);
        exit(1);
    }
    strcpy(newFeature->feature, featureName);
    // Free the temporary string returned by getChars()
    free(featureName);

    // If the features list is empty, set the new FeatureNode as the head of the list
    if (project->features == NULL) {
        project->features = newFeature;
    } else {
        // Traverse the list to find the last node
        FeatureNode *currentFeature = project->features;
        while (currentFeature->next != NULL) {
            currentFeature = currentFeature->next;
        }
        // Append the new node to the end of the list
        currentFeature->next = newFeature;
    }
}

// Function to remove a feature from a project
void removeFeatureFromProject(Project *project) {
        if (project->features == NULL) {
            printf("There are no features to remove.\n");
            return;
        }
        // Display available features to remove
        printf("Select a feature to remove:\n");
        FeatureNode *currentFeature = project->features;
        int i = 1;
        while (currentFeature != NULL) {
            printf("%d. %s\n", i, currentFeature->feature);
            currentFeature = currentFeature->next;
            i++;
        }
        int removeFeature;
        printf("Enter your choice: ");
        scanf("%d", &removeFeature);
        // Check if selection is valid
        if (removeFeature <= NO_FEATURES || removeFeature > i - 1) {
            printf("Invalid selection.\n");
            return;
        }
        // If the feature to remove is the head of the list
        if (removeFeature == 1) {
            FeatureNode *toRemove = project->features;
            project->features = project->features->next;
            free(toRemove->feature);
            free(toRemove);
            return;
        }

        // Traverse to the node before the one to remove
        currentFeature = project->features;
        for (int j = 1; j < removeFeature - 1; j++) {
            currentFeature = currentFeature->next;
        }

        // Check if the node to remove is not the last one
        if (currentFeature->next->next != NULL) {
            FeatureNode *toRemove = currentFeature->next;
            currentFeature->next = toRemove->next;
            free(toRemove->feature);
            free(toRemove);
        } else {
            // If the feature to remove is the last node
            FeatureNode *toRemove = currentFeature->next;
            currentFeature->next = NULL;
            free(toRemove->feature);
            free(toRemove);
        }
    }

// Function to free memory allocated for a worker
void freeWorker(Worker *worker) {
    // Check if the worker pointer is not NULL
    if (worker) {
        // Free memory allocated for worker's name
        free(worker->name);
        // Free memory allocated for worker's projects
        free(worker->projects);
        // Free memory allocated for the worker itself
        free(worker);
    }
}

// Function to free memory allocated for features in a linked list
void freeFeatures(FeatureNode *head) {
        if (head == NULL) {
            return; // Nothing to free
        }

        FeatureNode *current = head;
        while (current !=NULL) {
            FeatureNode *temp = current;
            current = current->next;
            // Free memory allocated for feature name
            free(temp->feature);
            // Free memory allocated for the feature node
            free(temp);
        }
    }

// Function to free memory allocated for a project
void freeProject(Project *project) {
    // Check if the project pointer is not NULL
    if (project) {
        // Free memory allocated for project name
        free(project->name);
        // Free memory allocated for project workers
        free(project->workers);
        // Free memory allocated for project features
        freeFeatures(project->features);
        // Free memory allocated for the project itself
        free(project);
    }
}

// Function to remove a worker from the company
void leaveCompany(Worker *workers[], int *workerCount, Project *projects[], int *projectCount) {
    if (*workerCount == NO_WORKERS) {
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }

    printf("Select a worker to leave the company:\n");
    // Display all workers for selection
    displayAllWorkers(workers, *workerCount);
    int index;
    printf("Enter the worker's number: ");
    scanf("%d", &index);

    if (index <= 0 || index > *workerCount) {
        printf("Invalid worker number.\n");
        return;
    }
    // Get the leaving worker and its index in the workers array
    Worker *leavingWorker = workers[index - 1];
    int leavingWorkerIndex = index - 1;

    // Remove the worker from all projects
    for (int i = 0; i < leavingWorker->projectCount; ) {
        Project *project = leavingWorker->projects[i];
        int workerIndex = FIRST_INDEX;

        // Find the worker in the project's workers array
        for (int j = 0; j < project->workerCount; j++) {
            if (project->workers[j] == leavingWorker) {
                workerIndex = j;
                break;
            }
        }

        // If the worker was found, remove them from the project
        if (workerIndex >= NO_WORKERS) {
            for (int j = workerIndex; j < project->workerCount - 1; j++) {
                project->workers[j] = project->workers[j + 1];
            }
            project->workerCount--;

            int projectIndex = FIRST_INDEX;
            for (int j = 0; j < *projectCount; j++) {
                if (projects[j] == project) {
                    projectIndex = j;
                    break;
                }
            }

            // If the project has no more workers, remove the project
            if (project->workerCount == NO_WORKERS) {
                for (int j = projectIndex; j < *projectCount - 1; j++) {
                    projects[j] = projects[j + 1];
                }
                freeProject(project);
                (*projectCount)--;
                // Remove the project from the worker's projects array
                for (int j = i; j < leavingWorker->projectCount - 1; j++) {
                    leavingWorker->projects[j] = leavingWorker->projects[j + 1];
                }
                leavingWorker->projectCount--;
                // Stay at the same index since the next project has been shifted
                continue;
            }
        }
        // Move to the next project
        i++;
    }

    // Remove the worker from the workers array
    for (int i = leavingWorkerIndex; i < *workerCount - 1; i++) {
        workers[i] = workers[i + 1];
    }
    (*workerCount)--;

    freeWorker(leavingWorker);
}

// Function to free all memory allocations for workers and projects
void freeAllAllocations(Worker *workers[], int workerCount, Project *projects[], int projectCount) {
    // Free memory allocated for each project
    for(int i=0;i<projectCount;i++){
        // Call freeProject function to deallocate memory for the project
        freeProject(projects[i]);
    }
    // Free memory allocated for each worker
    for(int j=0;j<workerCount;j++){
        // Call freeWorker function to deallocate memory for the worker
        freeWorker(workers[j]);
    }

}

int main()
{
    Worker *worker[MAX_WORKERS];
    Project *projects[MAX_PROJECTS];
    int ChoseNumber;
    int workerCount = 0;
    int projectCount=0;
    while(TRUE)
    {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &ChoseNumber);
        switch (ChoseNumber)
        {
            case JOIN_COPMANY:
            {
                joinCompany(worker, &workerCount);
                break;
            }
            case OPEN_PROJECT:
            {
                openNewProject(worker, workerCount,projects, &projectCount);
                break;
            }
            case JOIN_AN_EXIST_PROJECT:
            {
                workerJoinsProject(worker,workerCount, projects,projectCount);
                break;
            }
            case DISPLAY_PROJECTS:
            {
                displayAllProjects(projects,projectCount,DISPLAY_PROJECTS);
                break;
            }
            case DISPLAY_WORKERS:
            {
                displayWorkers(worker,workerCount);
                break;
            }
            case WORK_ON_EXIST_PROJECT:
            {
                workOnProject(worker,workerCount,projectCount);
                break;
            }
            case LEAVE_COMPANY:
            {
                leaveCompany(worker,&workerCount, projects,&projectCount);
                break;
            }
            case EXIT:
            {
                freeAllAllocations(worker,workerCount, projects,projectCount);
                printf("Exiting...");
                exit(1);
            }
            default:
            {
                printf("Invalid choice. Please try again.\n");
                break;
            }

        }

    }
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_DEPT 30
#define INITIAL_LOG_CAP 4
#define SCORE_THRESHOLD 60.0
#define ERROR_THRESHOLD 0.20

// Structure 1: Har individual task ka record
typedef struct {
    int task_id;
    double hours_spent;
    double quality_score; // 0.0 to 100.0
    int has_error;        // 1 = Error aaya, 0 = Clean kaam
    int month;            // 1 to 12
} TaskLog;

// Structure 2: Employee profile + Dynamic array of TaskLogs
typedef struct {
    int id;
    char name[MAX_NAME];
    char department[MAX_DEPT];
    
    TaskLog *logs;        // Dynamic memory pointer
    int log_count;
    int log_capacity;

    // Calculated KPIs
    int tasks_completed;
    double error_rate;
    double avg_completion_time;
    double productivity_score;
    double reliability_index;
    double overall_score;
    int is_flagged;
} Employee;

// --- Function Declarations ---
void add_employee(Employee **emp_list, int *emp_count, int *emp_cap);
void insert_employee_direct(Employee **emp_list, int *emp_count, int *emp_cap, int id, const char *name, const char *dept);
void insert_log_direct(Employee *emp, int task_id, double hrs, double qual, int err, int month);
void load_sample_data(Employee **emp_list, int *emp_count, int *emp_cap);

Employee* search_employee_by_id(Employee *emp_list, int emp_count, int id);
void add_task_log(Employee *emp);

double compute_productivity(int tasks, double total_hours);
double compute_reliability(double avg_quality, double error_rate);
void update_employee_kpis(Employee *emp, int filter_month);

void sort_employees_by_score(Employee *emp_list, int emp_count);
void display_dashboard(Employee *emp_list, int emp_count, const char *dept_filter, int month_filter);
void generate_summary_report(Employee *emp_list, int emp_count, const char *dept_filter, int month_filter);
double calculate_median(double *arr, int n);
void free_all_memory(Employee *emp_list, int emp_count);

int main() {
    int emp_cap = 5;
    int emp_count = 0;
    Employee *emp_list = (Employee *)malloc(emp_cap * sizeof(Employee));
    if (!emp_list) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    int choice;
    while (1) {
        printf("\n============================================\n");
        printf("   EMPLOYEE PERFORMANCE & KPI DASHBOARD\n");
        printf("============================================\n");
        printf("1. Add New Employee\n");
        printf("2. Log Task Performance for Employee\n");
        printf("3. View Ranked Dashboard & Flags\n");
        printf("4. Filter by Department & Month\n");
        printf("5. Search Employee by ID\n");
        printf("6. Summary Report (Mean & Median)\n");
        printf("7. Load Sample Demo Data (Quick Test)\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) break;

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            add_employee(&emp_list, &emp_count, &emp_cap);
        } else if (choice == 2) {
            int id;
            printf("Enter Employee ID: ");
            scanf("%d", &id);
            Employee *emp = search_employee_by_id(emp_list, emp_count, id);
            if (emp) {
                add_task_log(emp);
                update_employee_kpis(emp, 0);
            } else {
                printf("Employee ID %d nahi mila!\n", id);
            }
        } else if (choice == 3) {
            for (int i = 0; i < emp_count; i++) update_employee_kpis(&emp_list[i], 0);
            sort_employees_by_score(emp_list, emp_count);
            display_dashboard(emp_list, emp_count, "ALL", 0);
        } else if (choice == 4) {
            char dept[MAX_DEPT];
            int month;
            printf("Enter Department (e.g., IT, Sales, HR ya ALL): ");
            scanf("%s", dept);
            printf("Enter Month (1-12, ya 0 for ALL): ");
            scanf("%d", &month);

            for (int i = 0; i < emp_count; i++) update_employee_kpis(&emp_list[i], month);
            sort_employees_by_score(emp_list, emp_count);
            display_dashboard(emp_list, emp_count, dept, month);
        } else if (choice == 5) {
            int id;
            printf("Enter Employee ID: ");
            scanf("%d", &id);
            Employee *emp = search_employee_by_id(emp_list, emp_count, id);
            if (emp) {
                update_employee_kpis(emp, 0);
                printf("\n--- Employee Details ---\n");
                printf("ID: %d | Name: %s | Dept: %s\n", emp->id, emp->name, emp->department);
                printf("Tasks Done: %d | Avg Time: %.2f hrs | Error Rate: %.1f%%\n",
                       emp->tasks_completed, emp->avg_completion_time, emp->error_rate * 100);
                printf("Productivity: %.2f | Reliability: %.2f | Overall KPI: %.2f [%s]\n",
                       emp->productivity_score, emp->reliability_index, emp->overall_score,
                       emp->is_flagged ? "FLAGGED" : "OK");
            } else {
                printf("Employee record not found.\n");
            }
        } else if (choice == 6) {
            char dept[MAX_DEPT];
            int month;
            printf("Report Department (e.g., IT, Sales ya ALL): ");
            scanf("%s", dept);
            printf("Report Month (1-12, ya 0 for ALL): ");
            scanf("%d", &month);

            for (int i = 0; i < emp_count; i++) update_employee_kpis(&emp_list[i], month);
            generate_summary_report(emp_list, emp_count, dept, month);
        } else if (choice == 7) {
            load_sample_data(&emp_list, &emp_count, &emp_cap);
        } else {
            printf("Invalid choice! Dobara try karein.\n");
        }
    }

    free_all_memory(emp_list, emp_count);
    printf("All dynamic memory freed. Program exited safely.\n");
    return 0;
}

// --- Helper & Core Functions ---

void insert_employee_direct(Employee **emp_list, int *emp_count, int *emp_cap, int id, const char *name, const char *dept) {
    if (*emp_count >= *emp_cap) {
        *emp_cap *= 2;
        Employee *temp = (Employee *)realloc(*emp_list, (*emp_cap) * sizeof(Employee));
        if (!temp) return;
        *emp_list = temp;
    }
    Employee *e = &(*emp_list)[*emp_count];
    e->id = id;
    strcpy(e->name, name);
    strcpy(e->department, dept);
    e->log_count = 0;
    e->log_capacity = INITIAL_LOG_CAP;
    e->logs = (TaskLog *)malloc(e->log_capacity * sizeof(TaskLog));
    (*emp_count)++;
}

void insert_log_direct(Employee *emp, int task_id, double hrs, double qual, int err, int month) {
    if (emp->log_count >= emp->log_capacity) {
        emp->log_capacity *= 2;
        TaskLog *temp = (TaskLog *)realloc(emp->logs, emp->log_capacity * sizeof(TaskLog));
        if (!temp) return;
        emp->logs = temp;
    }
    TaskLog *l = &emp->logs[emp->log_count++];
    l->task_id = task_id;
    l->hours_spent = hrs;
    l->quality_score = qual;
    l->has_error = err;
    l->month = month;
}

void load_sample_data(Employee **emp_list, int *emp_count, int *emp_cap) {
    insert_employee_direct(emp_list, emp_count, emp_cap, 101, "Aarav_Sharma", "IT");
    insert_employee_direct(emp_list, emp_count, emp_cap, 102, "Priya_Verma", "Sales");
    insert_employee_direct(emp_list, emp_count, emp_cap, 103, "Rohan_Gupta", "IT");
    insert_employee_direct(emp_list, emp_count, emp_cap, 104, "Sneha_Singh", "HR");

    // Logs for 101 (High Performer)
    insert_log_direct(&(*emp_list)[*emp_count - 4], 1, 0.5, 95.0, 0, 10);
    insert_log_direct(&(*emp_list)[*emp_count - 4], 2, 0.6, 92.0, 0, 10);
    insert_log_direct(&(*emp_list)[*emp_count - 4], 3, 0.5, 96.0, 0, 11);

    // Logs for 102 (Good Performer)
    insert_log_direct(&(*emp_list)[*emp_count - 3], 4, 0.8, 85.0, 0, 10);
    insert_log_direct(&(*emp_list)[*emp_count - 3], 5, 0.7, 88.0, 0, 11);

    // Logs for 103 (Low Performer - Will be FLAGGED)
    insert_log_direct(&(*emp_list)[*emp_count - 2], 6, 2.0, 55.0, 1, 10);
    insert_log_direct(&(*emp_list)[*emp_count - 2], 7, 1.8, 60.0, 1, 11);

    // Logs for 104 (Average Performer)
    insert_log_direct(&(*emp_list)[*emp_count - 1], 8, 0.9, 80.0, 0, 11);

    printf("4 Sample Employees aur unke Task Logs load ho gaye! Ab Option 3 dabakar dashboard dekhein.\n");
}

void add_employee(Employee **emp_list, int *emp_count, int *emp_cap) {
    int id;
    char name[MAX_NAME], dept[MAX_DEPT];
    printf("Enter Employee ID: ");
    scanf("%d", &id);
    printf("Enter Name (use _ instead of space): ");
    scanf("%s", name);
    printf("Enter Department: ");
    scanf("%s", dept);

    insert_employee_direct(emp_list, emp_count, emp_cap, id, name, dept);
    printf("Employee '%s' added.\n", name);
}

Employee* search_employee_by_id(Employee *emp_list, int emp_count, int id) {
    for (int i = 0; i < emp_count; i++) {
        if (emp_list[i].id == id) return &emp_list[i];
    }
    return NULL;
}

void add_task_log(Employee *emp) {
    int tid, err, month;
    double hrs, qual;
    printf("Task ID: "); scanf("%d", &tid);
    printf("Hours Spent: "); scanf("%lf", &hrs);
    printf("Quality Score (0-100): "); scanf("%lf", &qual);
    printf("Error Occurred? (1=Yes, 0=No): "); scanf("%d", &err);
    printf("Month (1-12): "); scanf("%d", &month);

    insert_log_direct(emp, tid, hrs, qual, err, month);
    printf("Task #%d logged!\n", tid);
}

double compute_productivity(int tasks, double total_hours) {
    if (tasks == 0 || total_hours <= 0.0) return 0.0;
    double score = ((double)tasks / total_hours) * 50.0;
    return (score > 100.0) ? 100.0 : score;
}

double compute_reliability(double avg_quality, double error_rate) {
    double score = avg_quality * (1.0 - error_rate);
    return (score < 0.0) ? 0.0 : score;
}

void update_employee_kpis(Employee *emp, int filter_month) {
    int count = 0, errors = 0;
    double total_hours = 0.0, total_quality = 0.0;

    for (int i = 0; i < emp->log_count; i++) {
        if (filter_month == 0 || emp->logs[i].month == filter_month) {
            count++;
            total_hours += emp->logs[i].hours_spent;
            total_quality += emp->logs[i].quality_score;
            if (emp->logs[i].has_error) errors++;
        }
    }

    emp->tasks_completed = count;
    if (count == 0) {
        emp->error_rate = emp->avg_completion_time = 0.0;
        emp->productivity_score = emp->reliability_index = emp->overall_score = 0.0;
        emp->is_flagged = 1;
        return;
    }

    emp->error_rate = (double)errors / count;
    emp->avg_completion_time = total_hours / count;
    double avg_quality = total_quality / count;

    emp->productivity_score = compute_productivity(count, total_hours);
    emp->reliability_index = compute_reliability(avg_quality, emp->error_rate);
    emp->overall_score = (0.4 * emp->productivity_score) + (0.6 * emp->reliability_index);

    emp->is_flagged = (emp->overall_score < SCORE_THRESHOLD || emp->error_rate > ERROR_THRESHOLD) ? 1 : 0;
}

void sort_employees_by_score(Employee *emp_list, int emp_count) {
    for (int i = 0; i < emp_count - 1; i++) {
        for (int j = 0; j < emp_count - i - 1; j++) {
            if (emp_list[j].overall_score < emp_list[j + 1].overall_score) {
                Employee temp = emp_list[j];
                emp_list[j] = emp_list[j + 1];
                emp_list[j + 1] = temp;
            }
        }
    }
}

void display_dashboard(Employee *emp_list, int emp_count, const char *dept_filter, int month_filter) {
    printf("\n---------------------------------------------------------------------------------------\n");
    printf("RANKED KPI DASHBOARD [Dept: %s | Month: %d (0=All)]\n", dept_filter, month_filter);
    printf("---------------------------------------------------------------------------------------\n");
    printf("%-4s %-5s %-15s %-8s %-6s %-7s %-6s %-6s %-6s %-7s %-9s\n",
           "Rank", "ID", "Name", "Dept", "Tasks", "AvgHrs", "Err%", "Prod", "Rel", "KPI", "Status");
    printf("---------------------------------------------------------------------------------------\n");

    int rank = 1;
    for (int i = 0; i < emp_count; i++) {
        if (strcmp(dept_filter, "ALL") != 0 && strcmp(emp_list[i].department, dept_filter) != 0)
            continue;
        printf("%-4d %-5d %-15s %-8s %-6d %-7.2f %-6.1f %-6.1f %-6.1f %-7.1f %-9s\n",
               rank++, emp_list[i].id, emp_list[i].name, emp_list[i].department,
               emp_list[i].tasks_completed, emp_list[i].avg_completion_time,
               emp_list[i].error_rate * 100.0, emp_list[i].productivity_score,
               emp_list[i].reliability_index, emp_list[i].overall_score,
               emp_list[i].is_flagged ? "[FLAGGED]" : "OK");
    }
    printf("---------------------------------------------------------------------------------------\n");
}

double calculate_median(double *arr, int n) {
    if (n == 0) return 0.0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                double t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }
        }
    }
    return (n % 2 == 0) ? (arr[n / 2 - 1] + arr[n / 2]) / 2.0 : arr[n / 2];
}

void generate_summary_report(Employee *emp_list, int emp_count, const char *dept_filter, int month_filter) {
    double *scores = (double *)malloc(emp_count * sizeof(double));
    double *times = (double *)malloc(emp_count * sizeof(double));
    int n = 0, flagged = 0;
    double sum_score = 0.0, sum_time = 0.0, sum_err = 0.0;

    for (int i = 0; i < emp_count; i++) {
        if (strcmp(dept_filter, "ALL") != 0 && strcmp(emp_list[i].department, dept_filter) != 0)
            continue;
        scores[n] = emp_list[i].overall_score;
        times[n] = emp_list[i].avg_completion_time;
        sum_score += emp_list[i].overall_score;
        sum_time += emp_list[i].avg_completion_time;
        sum_err += emp_list[i].error_rate;
        if (emp_list[i].is_flagged) flagged++;
        n++;
    }

    if (n == 0) {
        printf("No data found for this filter.\n");
        free(scores); free(times);
        return;
    }

    printf("\n=== SUMMARY REPORT (Dept: %s | Month: %d) ===\n", dept_filter, month_filter);
    printf("Employees Evaluated : %d (Flagged: %d)\n", n, flagged);
    printf("KPI Score           : Mean = %.2f | Median = %.2f\n", sum_score / n, calculate_median(scores, n));
    printf("Completion Time     : Mean = %.2f hrs | Median = %.2f hrs\n", sum_time / n, calculate_median(times, n));
    printf("Average Error Rate  : %.2f%%\n", (sum_err / n) * 100.0);
    printf("===============================================\n");

    free(scores);
    free(times);
}

void free_all_memory(Employee *emp_list, int emp_count) {
    for (int i = 0; i < emp_count; i++) {
        free(emp_list[i].logs); // Pehle andar ke dynamic arrays free karein
    }
    free(emp_list); // Phir main array free karein
}

//time_edit.h

//Function declarations for RTC and laboratory time editing
void RTC_edit(void); 
void Lab_time_edit(u32 *st_hour,u32 *st_min,u32 *en_hour,u32 *en_min);

//Function declarations for editing laboratory start and end times
void starttime_edit(u32 *st_hour,u32 *st_min);
void endtime_edit(u32 *en_hour,u32 *en_min);

//Function declarations for displaying laboratory timings
void display_starttime(void);
void display_endtime(void);

//Function declaration for checking permitted laboratory access time
int time_boundary_check(void);

//Function declarations for interrupt initialization and menu operation
void Menu(void);
void Init_interrupt(void);

//Function declaration for checking password
int check_pwd(void);

#include <pebble_worker.h>


void worker_message_handler(uint16_t key, AppWorkerMessage *message){

}

void tick_handler_worker(struct tm *t, TimeUnits units){
  //load in old variables
  int alarm, start_hour, end_hour, start_minute, end_minute; 
  alarm = persist_read_int(0);
  start_hour = persist_read_int(1);
  end_hour = persist_read_int(2);
  start_minute = persist_read_int(3);
  end_minute = persist_read_int(4);
  
  // Validate input values
  if(start_hour < 0 || start_hour > 23 || end_hour < 0 || end_hour > 23 ||
     start_minute < 0 || start_minute > 59 || end_minute < 0 || end_minute > 59) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Invalid time configuration.");
    return;
  }
  
  // Get an activities mask
  int hours = t->tm_hour;
  int minutes = t->tm_min;
  HealthActivityMask activities = health_service_peek_current_activities();
  
  if(alarm != 1) {
    return;
  }
  
  // Determine if we're within the sleep time range
  bool within_range = false;
  
  // Handle overnight ranges (e.g., 22:00 to 6:30)
  if(end_hour < start_hour) {
    // Overnight range: either after start_hour OR before end_hour
    if(hours >= start_hour || hours < end_hour) {
      within_range = true;
    }
  } else {
    // Same-day range: between start_hour and end_hour
    if(hours > start_hour && hours < end_hour) {
      // Fully within range (between start and end hours)
      within_range = true;
    } else if(hours == start_hour && minutes >= start_minute) {
      // Same as start hour but past start minute
      within_range = true;
    } else if(hours == end_hour && minutes < end_minute) {
      // Same as end hour but before end minute
      within_range = true;
    }
  }
  
  if(within_range) {
    // Determine which bits are set, and hence which activity is active
    if(activities & HealthActivitySleep) {
      APP_LOG(APP_LOG_LEVEL_INFO, "The user is sleeping.");
      persist_write_int(6, 4320);
      worker_launch_app();
    } else if(activities & HealthActivityRestfulSleep) {
      APP_LOG(APP_LOG_LEVEL_INFO, "The user is sleeping peacefully.");
      persist_write_int(6, 4320);
      worker_launch_app();
    } else {
      APP_LOG(APP_LOG_LEVEL_INFO, "The user is not currently sleeping.");
      persist_write_int(6, 0);
    }
  } else {
    // Outside of sleep time range
    persist_write_int(6, 0);
  }
}

void worker_init(){
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler_worker);
  app_worker_message_subscribe(worker_message_handler);
}

void worker_deinit(){

}

int main(void){
  worker_init();
  worker_event_loop();
  worker_deinit();
}
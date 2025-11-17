#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>     // usleep()

/* ============================
   ENUM 정의 – 시스템 공통 사용
   ============================ */
typedef enum { //지워야함
    OBS_NONE,
    OBS_FRONT,
    OBS_LEFT,
    OBS_RIGHT,
    OBS_FL,
    OBS_FR,
    OBS_LR,
    OBS_FLR
} ObstacleCode; //지워야함

struct Obstacle {
    bool IsFront;
    bool IsLeft;
    bool IsRight;
};

typedef enum {
    MOTOR_STOP,
    MOTOR_FORWARD,
    MOTOR_BACKWARD,
    MOTOR_TURN_LEFT,
    MOTOR_TURN_RIGHT
} MotorCommand;

typedef enum {
    CLEAN_OFF,
    CLEAN_ON,
    CLEAN_POWERUP
} CleanerCommand;


/* ============================
   센서 인터페이스 (DFD 1.x)
   ============================ */
bool FrontSensor_Interface(void) {
    // TODO: HW 에뮬레이션 또는 랜덤값/파일 입력
    return false;
}

bool LeftSensor_Interface(void) {
    return false;
}

bool RightSensor_Interface(void) {
    return false;
}

bool DustSensor_Interface(void) {
    return true;
}


/* ============================
   장애물/먼지 판정 로직
   (DFD 1.5, 1.6)
   ============================ */
struct Obstacle Determine_Obstacle_Location(bool front, bool left, bool right)
{
    // if (front && left && right) return OBS_FLR;
    // if (front && left) return OBS_FL;
    // if (front && right) return OBS_FR;
    // if (left && right) return OBS_LR;
    // if (front) return OBS_FRONT;
    // if (left) return OBS_LEFT;
    // if (right) return OBS_RIGHT;
    // return OBS_NONE;

    struct Obstacle obstacleInfo;
    obstacleInfo.IsFront = front;
    obstacleInfo.IsLeft = left;
    obstacleInfo.IsRight = right;
    return obstacleInfo;
} //리턴 타입, 리턴해줄거 바꿔야함.

bool Determine_Dust_Existence(bool dust_input)
{
    // 단순 버전: 감지되면 true
    // TODO: 일정 Tick 동안 유지하는 기능 넣을 수 있음
    return dust_input;
}


/* ============================
   모터 / 클리너 인터페이스
   (DFD 2.2, 2.3)
   ============================ */
void Motor_Interface(MotorCommand cmd)
{
    switch (cmd) {
    case MOTOR_FORWARD:     printf("[Motor] Forward\n"); break;
    case MOTOR_BACKWARD:    printf("[Motor] Backward\n"); break;
    case MOTOR_TURN_LEFT:   printf("[Motor] Turn Left\n"); break;
    case MOTOR_TURN_RIGHT:  printf("[Motor] Turn Right\n"); break;
    case MOTOR_STOP:        printf("[Motor] Stop\n"); break;
    }
}

void Cleaner_Interface(CleanerCommand cmd)
{
    switch (cmd) {
    case CLEAN_OFF:      printf("[Cleaner] Off\n"); break;
    case CLEAN_ON:       printf("[Cleaner] On\n"); break;
    case CLEAN_POWERUP:  printf("[Cleaner] POWER UP\n"); break;
    }
}


/* ============================
   FSM 컨트롤러 (DFD 2.1.1)
   ============================ */
typedef enum {
    ST_MOVE_FORWARD,
    ST_MOVE_BACKWARD,
    ST_TURN_LEFT,
    ST_TURN_RIGHT
} State;

static State current_state = ST_MOVE_FORWARD;

void Controller(struct Obstacle obs, bool dust)
{
    MotorCommand motor_cmd = MOTOR_FORWARD;
    CleanerCommand cleaner_cmd = CLEAN_ON;

    /* ---- 1. 상태 전이 로직 (FSM) ---- */
    switch (current_state)
    {
    case ST_MOVE_FORWARD: //현재상태
            //조건문 -> 장애물 여부
        if (obs.IsFront && obs.IsLeft && obs.IsRight) //뒤로가기
            current_state = ST_MOVE_BACKWARD;
        else if (obs.IsFront && !obs.IsLeft)
            current_state = ST_TURN_LEFT; //turn left
        else if (obs.IsFront && obs.IsLeft && !obs.IsRight)
            current_state = ST_TURN_RIGHT; //turn right
        break;

    case ST_MOVE_BACKWARD: //
        if (obs.IsRight && obs.IsLeft) //keep backward
            current_state = ST_MOVE_BACKWARD; //한번더 할당 또는 아예 그대로
        break;
        if (!obs.IsLeft) //왼쪽 장애물 없을때
            current_state = ST_TURN_LEFT; //좌회전으로 전환
        break;
        if //여기부터 하면 됩니다~

    case ST_TURN_LEFT:
        if (obs == OBS_NONE)
            current_state = ST_MOVE_FORWARD;
        break;

    case ST_TURN_RIGHT:
        if (obs == OBS_NONE)
            current_state = ST_MOVE_FORWARD;
        break;
    }

    /* ---- 2. 상태 기반 명령 설정 ---- */
    switch (current_state)
    {
    case ST_MOVE_FORWARD:  motor_cmd = MOTOR_FORWARD;  break;
    case ST_MOVE_BACKWARD: motor_cmd = MOTOR_BACKWARD; break;
    case ST_TURN_LEFT:     motor_cmd = MOTOR_TURN_LEFT; break;
    case ST_TURN_RIGHT:    motor_cmd = MOTOR_TURN_RIGHT; break;
    }

    /* ---- 3. 먼지 존재 여부 → POWER UP ---- */
    if (dust)
        cleaner_cmd = CLEAN_POWERUP;
    else
        cleaner_cmd = CLEAN_ON;

    /* ---- 4. 실제 인터페이스 실행 ---- */
    Motor_Interface(motor_cmd);
    Cleaner_Interface(cleaner_cmd);
}


/* ============================
   MAIN LOOP
   ============================ */
int main(void)
{
    bool front, left, right, dust;
    struct Obstacle obs;

    while (1)
    {
        /* 1. 센서 읽기 */
        front = FrontSensor_Interface();
        left = LeftSensor_Interface();
        right = RightSensor_Interface();
        dust = DustSensor_Interface();

        /* 2. 판정 */
        obs = Determine_Obstacle_Location(front, left, right);
        bool dust_exist = Determine_Dust_Existence(dust);

        /* 3. 상태기계 컨트롤 */
        Controller(obs, dust_exist);

        /* 4. Tick */
        usleep(200000);  // 200ms
    }

    return 0;
}

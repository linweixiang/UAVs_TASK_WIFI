#pragma once
#include <cstdint>

#pragma pack(push,1)

struct ControlPacket
{
    uint8_t msg_type;  //1 traj 2 offboard 3 cmd

    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    float yaw;
    uint16_t mask;
    

    uint16_t command;
    float param1;
    float param2;
    float param3;
    float param4;
    float param5;
    float param6;
    float param7;

};

struct TelemetryPacket
{
    uint8_t msg_type; //10 status 11 odom 12 land 13 ack
 
    uint8_t system_status; 
    uint8_t base_mode;     
    uint32_t custom_mode;

    bool landed;

    float x;
    float y;
    float z;

    float vx;
    float vy;
    float vz;

    float q[4];

    uint16_t ack_command;
    uint8_t ack_result;
};

#pragma pack(pop)
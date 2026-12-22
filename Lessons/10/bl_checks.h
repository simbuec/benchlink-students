#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
static inline uint16_t bl_crc16(const uint8_t *p,size_t n){
    uint16_t c=0xffff;
    while(n--){
        c ^= *p++;
        for(int i=0;i<8;i++) c=(c>>1)^((c&1)?0xa001:0);
    }
    return c;
}
static inline uint8_t bl_crc8(const uint8_t *p,size_t n){
    uint8_t c=0;
    while(n--){
        c ^= *p++;
        for(int i=0;i<8;i++) c=(c>>1)^((c&1)?0x8c:0);
    }
    return c;
}
static inline int bl_hex(int c){
    if(c>='0'&&c<='9')return c-'0';
    if(c>='A'&&c<='F')return c-'A'+10;
    if(c>='a'&&c<='f')return c-'a'+10;
    return -1;
}
// Parse only the satellite count of a valid GGA fix. No coordinates leave the node.
static inline int bl_gga(const char *s,size_t n){
    if(n<10||s[0]!='$'||s[3]!='G'||s[4]!='G'||s[5]!='A'||s[6]!=',')return -1;
    int field=0,fix=0,count=0,digits=0;
    uint8_t sum=0;
    for(size_t i=1;i<n;i++){
        char c=s[i];
        if(c=='*'){
            if(i+3!=n || !fix || !digits || field<8)return -1;
            int h=bl_hex(s[i+1]),l=bl_hex(s[i+2]);
            return h>=0&&l>=0&&sum==16*h+l ? count : -1;
        }
        sum^=(uint8_t)c;
        if(c==','){field++;continue;}
        if(field==6)fix=(c>='1'&&c<='5');
        if(field==7){
            if(c<'0'||c>'9'||++digits>2)return -1;
            count=count*10+c-'0';
        }
    }
    return -1;
}
static inline bool bl_response(const uint8_t r[7],uint16_t *v){
    if(r[0]!=1||r[1]!=3||r[2]!=2||bl_crc16(r,5)!=(uint16_t)(r[5]|(r[6]<<8)))return false;
    *v=(uint16_t)((r[3]<<8)|r[4]);
    return true;
}

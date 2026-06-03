#pragma once

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned int       size_t;

typedef unsigned long int	uintptr_t;

constexpr uint8_t UINT8_MAX = 255;
constexpr uint16_t UINT16_MAX = 65535;
constexpr uint32_t UINT32_MAX = 4294967295U;



/*# define UINT8_MAX		(255)
# define UINT16_MAX		(65535)
# define UINT32_MAX		(4294967295U)*/

#define NULL ((void*)0)
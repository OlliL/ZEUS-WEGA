t MODULE
CONSTANT
  K := 7
  KN := -3
TYPE
  REC RECORD [a b BYTE w WORD l LONG]
EXTERNAL
  xdat WORD
GLOBAL
  other WORD
CONSTANT
  x000 := dZ < dZ
  x001 := dZ < dY
  x002 := dZ < (dZ + 2)
  x003 := dZ < (2 + dY)
  x004 := dZ < (dZ - 2)
  x005 := dZ < (dZ - dY)
  x006 := dZ < (dY + 2 - dZ)
  x007 := dZ < 3
  x008 := dZ < xdat
  x009 := dZ < (xdat + 1)
  x010 := dZ < dA
  x011 := dZ < (dA + 2)
  x012 := dY < dZ
  x013 := dY < dY
  x014 := dY < (dZ + 2)
  x015 := dY < (2 + dY)
  x016 := dY < (dZ - 2)
  x017 := dY < (dZ - dY)
  x018 := dY < (dY + 2 - dZ)
  x019 := dY < 3
  x020 := dY < xdat
  x021 := dY < (xdat + 1)
  x022 := dY < dA
  x023 := dY < (dA + 2)
  x024 := (dZ + 2) < dZ
  x025 := (dZ + 2) < dY
  x026 := (dZ + 2) < (dZ + 2)
  x027 := (dZ + 2) < (2 + dY)
  x028 := (dZ + 2) < (dZ - 2)
  x029 := (dZ + 2) < (dZ - dY)
  x030 := (dZ + 2) < (dY + 2 - dZ)
  x031 := (dZ + 2) < 3
  x032 := (dZ + 2) < xdat
  x033 := (dZ + 2) < (xdat + 1)
  x034 := (dZ + 2) < dA
  x035 := (dZ + 2) < (dA + 2)
  x036 := (2 + dY) < dZ
  x037 := (2 + dY) < dY
  x038 := (2 + dY) < (dZ + 2)
  x039 := (2 + dY) < (2 + dY)
  x040 := (2 + dY) < (dZ - 2)
  x041 := (2 + dY) < (dZ - dY)
  x042 := (2 + dY) < (dY + 2 - dZ)
  x043 := (2 + dY) < 3
  x044 := (2 + dY) < xdat
  x045 := (2 + dY) < (xdat + 1)
  x046 := (2 + dY) < dA
  x047 := (2 + dY) < (dA + 2)
  x048 := (dZ - 2) < dZ
  x049 := (dZ - 2) < dY
  x050 := (dZ - 2) < (dZ + 2)
  x051 := (dZ - 2) < (2 + dY)
  x052 := (dZ - 2) < (dZ - 2)
  x053 := (dZ - 2) < (dZ - dY)
  x054 := (dZ - 2) < (dY + 2 - dZ)
  x055 := (dZ - 2) < 3
  x056 := (dZ - 2) < xdat
  x057 := (dZ - 2) < (xdat + 1)
  x058 := (dZ - 2) < dA
  x059 := (dZ - 2) < (dA + 2)
  x060 := (dZ - dY) < dZ
  x061 := (dZ - dY) < dY
  x062 := (dZ - dY) < (dZ + 2)
  x063 := (dZ - dY) < (2 + dY)
  x064 := (dZ - dY) < (dZ - 2)
  x065 := (dZ - dY) < (dZ - dY)
  x066 := (dZ - dY) < (dY + 2 - dZ)
  x067 := (dZ - dY) < 3
  x068 := (dZ - dY) < xdat
  x069 := (dZ - dY) < (xdat + 1)
  x070 := (dZ - dY) < dA
  x071 := (dZ - dY) < (dA + 2)
  x072 := (dY + 2 - dZ) < dZ
  x073 := (dY + 2 - dZ) < dY
  x074 := (dY + 2 - dZ) < (dZ + 2)
  x075 := (dY + 2 - dZ) < (2 + dY)
  x076 := (dY + 2 - dZ) < (dZ - 2)
  x077 := (dY + 2 - dZ) < (dZ - dY)
  x078 := (dY + 2 - dZ) < (dY + 2 - dZ)
  x079 := (dY + 2 - dZ) < 3
  x080 := (dY + 2 - dZ) < xdat
  x081 := (dY + 2 - dZ) < (xdat + 1)
  x082 := (dY + 2 - dZ) < dA
  x083 := (dY + 2 - dZ) < (dA + 2)
  x084 := 3 < dZ
  x085 := 3 < dY
  x086 := 3 < (dZ + 2)
  x087 := 3 < (2 + dY)
  x088 := 3 < (dZ - 2)
  x089 := 3 < (dZ - dY)
  x090 := 3 < (dY + 2 - dZ)
  x091 := 3 < 3
  x092 := 3 < xdat
  x093 := 3 < (xdat + 1)
  x094 := 3 < dA
  x095 := 3 < (dA + 2)
  x096 := xdat < dZ
  x097 := xdat < dY
  x098 := xdat < (dZ + 2)
  x099 := xdat < (2 + dY)
  x100 := xdat < (dZ - 2)
  x101 := xdat < (dZ - dY)
  x102 := xdat < (dY + 2 - dZ)
  x103 := xdat < 3
  x104 := xdat < xdat
  x105 := xdat < (xdat + 1)
  x106 := xdat < dA
  x107 := xdat < (dA + 2)
  x108 := (xdat + 1) < dZ
  x109 := (xdat + 1) < dY
  x110 := (xdat + 1) < (dZ + 2)
  x111 := (xdat + 1) < (2 + dY)
  x112 := (xdat + 1) < (dZ - 2)
  x113 := (xdat + 1) < (dZ - dY)
  x114 := (xdat + 1) < (dY + 2 - dZ)
  x115 := (xdat + 1) < 3
  x116 := (xdat + 1) < xdat
  x117 := (xdat + 1) < (xdat + 1)
  x118 := (xdat + 1) < dA
  x119 := (xdat + 1) < (dA + 2)
  x120 := dA < dZ
  x121 := dA < dY
  x122 := dA < (dZ + 2)
  x123 := dA < (2 + dY)
  x124 := dA < (dZ - 2)
  x125 := dA < (dZ - dY)
  x126 := dA < (dY + 2 - dZ)
  x127 := dA < 3
  x128 := dA < xdat
  x129 := dA < (xdat + 1)
  x130 := dA < dA
  x131 := dA < (dA + 2)
  x132 := (dA + 2) < dZ
  x133 := (dA + 2) < dY
  x134 := (dA + 2) < (dZ + 2)
  x135 := (dA + 2) < (2 + dY)
  x136 := (dA + 2) < (dZ - 2)
  x137 := (dA + 2) < (dZ - dY)
  x138 := (dA + 2) < (dY + 2 - dZ)
  x139 := (dA + 2) < 3
  x140 := (dA + 2) < xdat
  x141 := (dA + 2) < (xdat + 1)
  x142 := (dA + 2) < dA
  x143 := (dA + 2) < (dA + 2)
GLOBAL
  dA WORD
  dB ARRAY [3 WORD]
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ldl rr4,#x000
  ldl rr4,#x001
  ldl rr4,#x002
  ldl rr4,#x003
  ldl rr4,#x004
  ldl rr4,#x005
  ldl rr4,#x006
  ldl rr4,#x007
  ldl rr4,#x008
  ldl rr4,#x009
  ldl rr4,#x010
  ldl rr4,#x011
  ldl rr4,#x012
  ldl rr4,#x013
  ldl rr4,#x014
  ldl rr4,#x015
  ldl rr4,#x016
  ldl rr4,#x017
  ldl rr4,#x018
  ldl rr4,#x019
  ldl rr4,#x020
  ldl rr4,#x021
  ldl rr4,#x022
  ldl rr4,#x023
  ldl rr4,#x024
  ldl rr4,#x025
  ldl rr4,#x026
  ldl rr4,#x027
  ldl rr4,#x028
  ldl rr4,#x029
  ldl rr4,#x030
  ldl rr4,#x031
  ldl rr4,#x032
  ldl rr4,#x033
  ldl rr4,#x034
  ldl rr4,#x035
  ldl rr4,#x036
  ldl rr4,#x037
  ldl rr4,#x038
  ldl rr4,#x039
  ldl rr4,#x040
  ldl rr4,#x041
  ldl rr4,#x042
  ldl rr4,#x043
  ldl rr4,#x044
  ldl rr4,#x045
  ldl rr4,#x046
  ldl rr4,#x047
  ldl rr4,#x048
  ldl rr4,#x049
  ldl rr4,#x050
  ldl rr4,#x051
  ldl rr4,#x052
  ldl rr4,#x053
  ldl rr4,#x054
  ldl rr4,#x055
  ldl rr4,#x056
  ldl rr4,#x057
  ldl rr4,#x058
  ldl rr4,#x059
  ldl rr4,#x060
  ldl rr4,#x061
  ldl rr4,#x062
  ldl rr4,#x063
  ldl rr4,#x064
  ldl rr4,#x065
  ldl rr4,#x066
  ldl rr4,#x067
  ldl rr4,#x068
  ldl rr4,#x069
  ldl rr4,#x070
  ldl rr4,#x071
  ldl rr4,#x072
  ldl rr4,#x073
  ldl rr4,#x074
  ldl rr4,#x075
  ldl rr4,#x076
  ldl rr4,#x077
  ldl rr4,#x078
  ldl rr4,#x079
  ldl rr4,#x080
  ldl rr4,#x081
  ldl rr4,#x082
  ldl rr4,#x083
  ldl rr4,#x084
  ldl rr4,#x085
  ldl rr4,#x086
  ldl rr4,#x087
  ldl rr4,#x088
  ldl rr4,#x089
  ldl rr4,#x090
  ldl rr4,#x091
  ldl rr4,#x092
  ldl rr4,#x093
  ldl rr4,#x094
  ldl rr4,#x095
  ldl rr4,#x096
  ldl rr4,#x097
  ldl rr4,#x098
  ldl rr4,#x099
  ldl rr4,#x100
  ldl rr4,#x101
  ldl rr4,#x102
  ldl rr4,#x103
  ldl rr4,#x104
  ldl rr4,#x105
  ldl rr4,#x106
  ldl rr4,#x107
  ldl rr4,#x108
  ldl rr4,#x109
  ldl rr4,#x110
  ldl rr4,#x111
  ldl rr4,#x112
  ldl rr4,#x113
  ldl rr4,#x114
  ldl rr4,#x115
  ldl rr4,#x116
  ldl rr4,#x117
  ldl rr4,#x118
  ldl rr4,#x119
  ldl rr4,#x120
  ldl rr4,#x121
  ldl rr4,#x122
  ldl rr4,#x123
  ldl rr4,#x124
  ldl rr4,#x125
  ldl rr4,#x126
  ldl rr4,#x127
  ldl rr4,#x128
  ldl rr4,#x129
  ldl rr4,#x130
  ldl rr4,#x131
  ldl rr4,#x132
  ldl rr4,#x133
  ldl rr4,#x134
  ldl rr4,#x135
  ldl rr4,#x136
  ldl rr4,#x137
  ldl rr4,#x138
  ldl rr4,#x139
  ldl rr4,#x140
  ldl rr4,#x141
  ldl rr4,#x142
  ldl rr4,#x143
fwd:
  ret
END tproc
GLOBAL
  dY WORD
  dZ WORD
END t

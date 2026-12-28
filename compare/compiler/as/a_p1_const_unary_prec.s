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
  u000 := -0
  u001 := -1
  u002 := -5
  u003 := --5
  u004 := -%7F
  u005 := -%FF
  u006 := -%7FFF
  u007 := -%FFFF
  u008 := -%8000
  u009 := -%12345678
  u010 := -%FFFFFFFF
  u011 := -'A'
  u012 := -'AB'
  u013 := -K
  u014 := -KN
  u015 := -SIZEOF REC
  u016 := -xdat
  u017 := -other
  u018 := -33
  u019 := -16
  u020 := -32
  u021 := -dA
  u022 := -dB
  u023 := -dZ
  u024 := -SIZEOF dB
  u025 := +0
  u026 := +1
  u027 := +5
  u028 := +-5
  u029 := +%7F
  u030 := +%FF
  u031 := +%7FFF
  u032 := +%FFFF
  u033 := +%8000
  u034 := +%12345678
  u035 := +%FFFFFFFF
  u036 := +'A'
  u037 := +'AB'
  u038 := +K
  u039 := +KN
  u040 := +SIZEOF REC
  u041 := +xdat
  u042 := +other
  u043 := +33
  u044 := +16
  u045 := +32
  u046 := +dA
  u047 := +dB
  u048 := +dZ
  u049 := +SIZEOF dB
  u050 := LNOT 0
  u051 := LNOT 1
  u052 := LNOT 5
  u053 := LNOT -5
  u054 := LNOT %7F
  u055 := LNOT %FF
  u056 := LNOT %7FFF
  u057 := LNOT %FFFF
  u058 := LNOT %8000
  u059 := LNOT %12345678
  u060 := LNOT %FFFFFFFF
  u061 := LNOT 'A'
  u062 := LNOT 'AB'
  u063 := LNOT K
  u064 := LNOT KN
  u065 := LNOT SIZEOF REC
  u066 := LNOT xdat
  u067 := LNOT other
  u068 := LNOT 33
  u069 := LNOT 16
  u070 := LNOT 32
  u071 := LNOT dA
  u072 := LNOT dB
  u073 := LNOT dZ
  u074 := LNOT SIZEOF dB
  u075 := - -0
  u076 := - -1
  u077 := - -5
  u078 := - --5
  u079 := - -%7F
  u080 := - -%FF
  u081 := - -%7FFF
  u082 := - -%FFFF
  u083 := - -%8000
  u084 := - -%12345678
  u085 := - -%FFFFFFFF
  u086 := - -'A'
  u087 := - -'AB'
  u088 := - -K
  u089 := - -KN
  u090 := - -SIZEOF REC
  u091 := - -xdat
  u092 := - -other
  u093 := - -33
  u094 := - -16
  u095 := - -32
  u096 := - -dA
  u097 := - -dB
  u098 := - -dZ
  u099 := - -SIZEOF dB
  u100 := LNOT LNOT 0
  u101 := LNOT LNOT 1
  u102 := LNOT LNOT 5
  u103 := LNOT LNOT -5
  u104 := LNOT LNOT %7F
  u105 := LNOT LNOT %FF
  u106 := LNOT LNOT %7FFF
  u107 := LNOT LNOT %FFFF
  u108 := LNOT LNOT %8000
  u109 := LNOT LNOT %12345678
  u110 := LNOT LNOT %FFFFFFFF
  u111 := LNOT LNOT 'A'
  u112 := LNOT LNOT 'AB'
  u113 := LNOT LNOT K
  u114 := LNOT LNOT KN
  u115 := LNOT LNOT SIZEOF REC
  u116 := LNOT LNOT xdat
  u117 := LNOT LNOT other
  u118 := LNOT LNOT 33
  u119 := LNOT LNOT 16
  u120 := LNOT LNOT 32
  u121 := LNOT LNOT dA
  u122 := LNOT LNOT dB
  u123 := LNOT LNOT dZ
  u124 := LNOT LNOT SIZEOF dB
  p000 := 7 + 3 + 2
  p001 := 7 + 3 - 2
  p002 := 7 + 3 * 2
  p003 := 7 + 3 / 2
  p004 := 7 + 3 MOD 2
  p005 := 7 + 3 SHL 2
  p006 := 7 + 3 SHR 2
  p007 := 7 + 3 LAND 2
  p008 := 7 + 3 LOR 2
  p009 := 7 + 3 LXOR 2
  p010 := 7 + 3 = 2
  p011 := 7 + 3 <> 2
  p012 := 7 + 3 < 2
  p013 := 7 + 3 > 2
  p014 := 7 + 3 <= 2
  p015 := 7 + 3 >= 2
  p016 := 7 - 3 + 2
  p017 := 7 - 3 - 2
  p018 := 7 - 3 * 2
  p019 := 7 - 3 / 2
  p020 := 7 - 3 MOD 2
  p021 := 7 - 3 SHL 2
  p022 := 7 - 3 SHR 2
  p023 := 7 - 3 LAND 2
  p024 := 7 - 3 LOR 2
  p025 := 7 - 3 LXOR 2
  p026 := 7 - 3 = 2
  p027 := 7 - 3 <> 2
  p028 := 7 - 3 < 2
  p029 := 7 - 3 > 2
  p030 := 7 - 3 <= 2
  p031 := 7 - 3 >= 2
  p032 := 7 * 3 + 2
  p033 := 7 * 3 - 2
  p034 := 7 * 3 * 2
  p035 := 7 * 3 / 2
  p036 := 7 * 3 MOD 2
  p037 := 7 * 3 SHL 2
  p038 := 7 * 3 SHR 2
  p039 := 7 * 3 LAND 2
  p040 := 7 * 3 LOR 2
  p041 := 7 * 3 LXOR 2
  p042 := 7 * 3 = 2
  p043 := 7 * 3 <> 2
  p044 := 7 * 3 < 2
  p045 := 7 * 3 > 2
  p046 := 7 * 3 <= 2
  p047 := 7 * 3 >= 2
  p048 := 7 / 3 + 2
  p049 := 7 / 3 - 2
  p050 := 7 / 3 * 2
  p051 := 7 / 3 / 2
  p052 := 7 / 3 MOD 2
  p053 := 7 / 3 SHL 2
  p054 := 7 / 3 SHR 2
  p055 := 7 / 3 LAND 2
  p056 := 7 / 3 LOR 2
  p057 := 7 / 3 LXOR 2
  p058 := 7 / 3 = 2
  p059 := 7 / 3 <> 2
  p060 := 7 / 3 < 2
  p061 := 7 / 3 > 2
  p062 := 7 / 3 <= 2
  p063 := 7 / 3 >= 2
  p064 := 7 MOD 3 + 2
  p065 := 7 MOD 3 - 2
  p066 := 7 MOD 3 * 2
  p067 := 7 MOD 3 / 2
  p068 := 7 MOD 3 MOD 2
  p069 := 7 MOD 3 SHL 2
  p070 := 7 MOD 3 SHR 2
  p071 := 7 MOD 3 LAND 2
  p072 := 7 MOD 3 LOR 2
  p073 := 7 MOD 3 LXOR 2
  p074 := 7 MOD 3 = 2
  p075 := 7 MOD 3 <> 2
  p076 := 7 MOD 3 < 2
  p077 := 7 MOD 3 > 2
  p078 := 7 MOD 3 <= 2
  p079 := 7 MOD 3 >= 2
  p080 := 7 SHL 3 + 2
  p081 := 7 SHL 3 - 2
  p082 := 7 SHL 3 * 2
  p083 := 7 SHL 3 / 2
  p084 := 7 SHL 3 MOD 2
  p085 := 7 SHL 3 SHL 2
  p086 := 7 SHL 3 SHR 2
  p087 := 7 SHL 3 LAND 2
  p088 := 7 SHL 3 LOR 2
  p089 := 7 SHL 3 LXOR 2
  p090 := 7 SHL 3 = 2
  p091 := 7 SHL 3 <> 2
  p092 := 7 SHL 3 < 2
  p093 := 7 SHL 3 > 2
  p094 := 7 SHL 3 <= 2
  p095 := 7 SHL 3 >= 2
  p096 := 7 SHR 3 + 2
  p097 := 7 SHR 3 - 2
  p098 := 7 SHR 3 * 2
  p099 := 7 SHR 3 / 2
  p100 := 7 SHR 3 MOD 2
  p101 := 7 SHR 3 SHL 2
  p102 := 7 SHR 3 SHR 2
  p103 := 7 SHR 3 LAND 2
  p104 := 7 SHR 3 LOR 2
  p105 := 7 SHR 3 LXOR 2
  p106 := 7 SHR 3 = 2
  p107 := 7 SHR 3 <> 2
  p108 := 7 SHR 3 < 2
  p109 := 7 SHR 3 > 2
  p110 := 7 SHR 3 <= 2
  p111 := 7 SHR 3 >= 2
  p112 := 7 LAND 3 + 2
  p113 := 7 LAND 3 - 2
  p114 := 7 LAND 3 * 2
  p115 := 7 LAND 3 / 2
  p116 := 7 LAND 3 MOD 2
  p117 := 7 LAND 3 SHL 2
  p118 := 7 LAND 3 SHR 2
  p119 := 7 LAND 3 LAND 2
  p120 := 7 LAND 3 LOR 2
  p121 := 7 LAND 3 LXOR 2
  p122 := 7 LAND 3 = 2
  p123 := 7 LAND 3 <> 2
  p124 := 7 LAND 3 < 2
  p125 := 7 LAND 3 > 2
  p126 := 7 LAND 3 <= 2
  p127 := 7 LAND 3 >= 2
  p128 := 7 LOR 3 + 2
  p129 := 7 LOR 3 - 2
  p130 := 7 LOR 3 * 2
  p131 := 7 LOR 3 / 2
  p132 := 7 LOR 3 MOD 2
  p133 := 7 LOR 3 SHL 2
  p134 := 7 LOR 3 SHR 2
  p135 := 7 LOR 3 LAND 2
  p136 := 7 LOR 3 LOR 2
  p137 := 7 LOR 3 LXOR 2
  p138 := 7 LOR 3 = 2
  p139 := 7 LOR 3 <> 2
  p140 := 7 LOR 3 < 2
  p141 := 7 LOR 3 > 2
  p142 := 7 LOR 3 <= 2
  p143 := 7 LOR 3 >= 2
  p144 := 7 LXOR 3 + 2
  p145 := 7 LXOR 3 - 2
  p146 := 7 LXOR 3 * 2
  p147 := 7 LXOR 3 / 2
  p148 := 7 LXOR 3 MOD 2
  p149 := 7 LXOR 3 SHL 2
  p150 := 7 LXOR 3 SHR 2
  p151 := 7 LXOR 3 LAND 2
  p152 := 7 LXOR 3 LOR 2
  p153 := 7 LXOR 3 LXOR 2
  p154 := 7 LXOR 3 = 2
  p155 := 7 LXOR 3 <> 2
  p156 := 7 LXOR 3 < 2
  p157 := 7 LXOR 3 > 2
  p158 := 7 LXOR 3 <= 2
  p159 := 7 LXOR 3 >= 2
  p160 := 7 = 3 + 2
  p161 := 7 = 3 - 2
  p162 := 7 = 3 * 2
  p163 := 7 = 3 / 2
  p164 := 7 = 3 MOD 2
  p165 := 7 = 3 SHL 2
  p166 := 7 = 3 SHR 2
  p167 := 7 = 3 LAND 2
  p168 := 7 = 3 LOR 2
  p169 := 7 = 3 LXOR 2
  p170 := 7 = 3 = 2
  p171 := 7 = 3 <> 2
  p172 := 7 = 3 < 2
  p173 := 7 = 3 > 2
  p174 := 7 = 3 <= 2
  p175 := 7 = 3 >= 2
  p176 := 7 <> 3 + 2
  p177 := 7 <> 3 - 2
  p178 := 7 <> 3 * 2
  p179 := 7 <> 3 / 2
  p180 := 7 <> 3 MOD 2
  p181 := 7 <> 3 SHL 2
  p182 := 7 <> 3 SHR 2
  p183 := 7 <> 3 LAND 2
  p184 := 7 <> 3 LOR 2
  p185 := 7 <> 3 LXOR 2
  p186 := 7 <> 3 = 2
  p187 := 7 <> 3 <> 2
  p188 := 7 <> 3 < 2
  p189 := 7 <> 3 > 2
  p190 := 7 <> 3 <= 2
  p191 := 7 <> 3 >= 2
  p192 := 7 < 3 + 2
  p193 := 7 < 3 - 2
  p194 := 7 < 3 * 2
  p195 := 7 < 3 / 2
  p196 := 7 < 3 MOD 2
  p197 := 7 < 3 SHL 2
  p198 := 7 < 3 SHR 2
  p199 := 7 < 3 LAND 2
  p200 := 7 < 3 LOR 2
  p201 := 7 < 3 LXOR 2
  p202 := 7 < 3 = 2
  p203 := 7 < 3 <> 2
  p204 := 7 < 3 < 2
  p205 := 7 < 3 > 2
  p206 := 7 < 3 <= 2
  p207 := 7 < 3 >= 2
  p208 := 7 > 3 + 2
  p209 := 7 > 3 - 2
  p210 := 7 > 3 * 2
  p211 := 7 > 3 / 2
  p212 := 7 > 3 MOD 2
  p213 := 7 > 3 SHL 2
  p214 := 7 > 3 SHR 2
  p215 := 7 > 3 LAND 2
  p216 := 7 > 3 LOR 2
  p217 := 7 > 3 LXOR 2
  p218 := 7 > 3 = 2
  p219 := 7 > 3 <> 2
  p220 := 7 > 3 < 2
  p221 := 7 > 3 > 2
  p222 := 7 > 3 <= 2
  p223 := 7 > 3 >= 2
  p224 := 7 <= 3 + 2
  p225 := 7 <= 3 - 2
  p226 := 7 <= 3 * 2
  p227 := 7 <= 3 / 2
  p228 := 7 <= 3 MOD 2
  p229 := 7 <= 3 SHL 2
  p230 := 7 <= 3 SHR 2
  p231 := 7 <= 3 LAND 2
  p232 := 7 <= 3 LOR 2
  p233 := 7 <= 3 LXOR 2
  p234 := 7 <= 3 = 2
  p235 := 7 <= 3 <> 2
  p236 := 7 <= 3 < 2
  p237 := 7 <= 3 > 2
  p238 := 7 <= 3 <= 2
  p239 := 7 <= 3 >= 2
  p240 := 7 >= 3 + 2
  p241 := 7 >= 3 - 2
  p242 := 7 >= 3 * 2
  p243 := 7 >= 3 / 2
  p244 := 7 >= 3 MOD 2
  p245 := 7 >= 3 SHL 2
  p246 := 7 >= 3 SHR 2
  p247 := 7 >= 3 LAND 2
  p248 := 7 >= 3 LOR 2
  p249 := 7 >= 3 LXOR 2
  p250 := 7 >= 3 = 2
  p251 := 7 >= 3 <> 2
  p252 := 7 >= 3 < 2
  p253 := 7 >= 3 > 2
  p254 := 7 >= 3 <= 2
  p255 := 7 >= 3 >= 2
  q000 := (7 + 3) + 2
  q001 := (7 + 3) - 2
  q002 := (7 + 3) * 2
  q003 := (7 + 3) / 2
  q004 := (7 + 3) MOD 2
  q005 := (7 + 3) SHL 2
  q006 := (7 + 3) SHR 2
  q007 := (7 + 3) LAND 2
  q008 := (7 + 3) LOR 2
  q009 := (7 + 3) LXOR 2
  q010 := (7 + 3) = 2
  q011 := (7 + 3) <> 2
  q012 := (7 + 3) < 2
  q013 := (7 + 3) > 2
  q014 := (7 + 3) <= 2
  q015 := (7 + 3) >= 2
  q016 := (7 - 3) + 2
  q017 := (7 - 3) - 2
  q018 := (7 - 3) * 2
  q019 := (7 - 3) / 2
  q020 := (7 - 3) MOD 2
  q021 := (7 - 3) SHL 2
  q022 := (7 - 3) SHR 2
  q023 := (7 - 3) LAND 2
  q024 := (7 - 3) LOR 2
  q025 := (7 - 3) LXOR 2
  q026 := (7 - 3) = 2
  q027 := (7 - 3) <> 2
  q028 := (7 - 3) < 2
  q029 := (7 - 3) > 2
  q030 := (7 - 3) <= 2
  q031 := (7 - 3) >= 2
  q032 := (7 * 3) + 2
  q033 := (7 * 3) - 2
  q034 := (7 * 3) * 2
  q035 := (7 * 3) / 2
  q036 := (7 * 3) MOD 2
  q037 := (7 * 3) SHL 2
  q038 := (7 * 3) SHR 2
  q039 := (7 * 3) LAND 2
  q040 := (7 * 3) LOR 2
  q041 := (7 * 3) LXOR 2
  q042 := (7 * 3) = 2
  q043 := (7 * 3) <> 2
  q044 := (7 * 3) < 2
  q045 := (7 * 3) > 2
  q046 := (7 * 3) <= 2
  q047 := (7 * 3) >= 2
  q048 := (7 / 3) + 2
  q049 := (7 / 3) - 2
  q050 := (7 / 3) * 2
  q051 := (7 / 3) / 2
  q052 := (7 / 3) MOD 2
  q053 := (7 / 3) SHL 2
  q054 := (7 / 3) SHR 2
  q055 := (7 / 3) LAND 2
  q056 := (7 / 3) LOR 2
  q057 := (7 / 3) LXOR 2
  q058 := (7 / 3) = 2
  q059 := (7 / 3) <> 2
  q060 := (7 / 3) < 2
  q061 := (7 / 3) > 2
  q062 := (7 / 3) <= 2
  q063 := (7 / 3) >= 2
  q064 := (7 MOD 3) + 2
  q065 := (7 MOD 3) - 2
  q066 := (7 MOD 3) * 2
  q067 := (7 MOD 3) / 2
  q068 := (7 MOD 3) MOD 2
  q069 := (7 MOD 3) SHL 2
  q070 := (7 MOD 3) SHR 2
  q071 := (7 MOD 3) LAND 2
  q072 := (7 MOD 3) LOR 2
  q073 := (7 MOD 3) LXOR 2
  q074 := (7 MOD 3) = 2
  q075 := (7 MOD 3) <> 2
  q076 := (7 MOD 3) < 2
  q077 := (7 MOD 3) > 2
  q078 := (7 MOD 3) <= 2
  q079 := (7 MOD 3) >= 2
  q080 := (7 SHL 3) + 2
  q081 := (7 SHL 3) - 2
  q082 := (7 SHL 3) * 2
  q083 := (7 SHL 3) / 2
  q084 := (7 SHL 3) MOD 2
  q085 := (7 SHL 3) SHL 2
  q086 := (7 SHL 3) SHR 2
  q087 := (7 SHL 3) LAND 2
  q088 := (7 SHL 3) LOR 2
  q089 := (7 SHL 3) LXOR 2
  q090 := (7 SHL 3) = 2
  q091 := (7 SHL 3) <> 2
  q092 := (7 SHL 3) < 2
  q093 := (7 SHL 3) > 2
  q094 := (7 SHL 3) <= 2
  q095 := (7 SHL 3) >= 2
  q096 := (7 SHR 3) + 2
  q097 := (7 SHR 3) - 2
  q098 := (7 SHR 3) * 2
  q099 := (7 SHR 3) / 2
  q100 := (7 SHR 3) MOD 2
  q101 := (7 SHR 3) SHL 2
  q102 := (7 SHR 3) SHR 2
  q103 := (7 SHR 3) LAND 2
  q104 := (7 SHR 3) LOR 2
  q105 := (7 SHR 3) LXOR 2
  q106 := (7 SHR 3) = 2
  q107 := (7 SHR 3) <> 2
  q108 := (7 SHR 3) < 2
  q109 := (7 SHR 3) > 2
  q110 := (7 SHR 3) <= 2
  q111 := (7 SHR 3) >= 2
  q112 := (7 LAND 3) + 2
  q113 := (7 LAND 3) - 2
  q114 := (7 LAND 3) * 2
  q115 := (7 LAND 3) / 2
  q116 := (7 LAND 3) MOD 2
  q117 := (7 LAND 3) SHL 2
  q118 := (7 LAND 3) SHR 2
  q119 := (7 LAND 3) LAND 2
  q120 := (7 LAND 3) LOR 2
  q121 := (7 LAND 3) LXOR 2
  q122 := (7 LAND 3) = 2
  q123 := (7 LAND 3) <> 2
  q124 := (7 LAND 3) < 2
  q125 := (7 LAND 3) > 2
  q126 := (7 LAND 3) <= 2
  q127 := (7 LAND 3) >= 2
  q128 := (7 LOR 3) + 2
  q129 := (7 LOR 3) - 2
  q130 := (7 LOR 3) * 2
  q131 := (7 LOR 3) / 2
  q132 := (7 LOR 3) MOD 2
  q133 := (7 LOR 3) SHL 2
  q134 := (7 LOR 3) SHR 2
  q135 := (7 LOR 3) LAND 2
  q136 := (7 LOR 3) LOR 2
  q137 := (7 LOR 3) LXOR 2
  q138 := (7 LOR 3) = 2
  q139 := (7 LOR 3) <> 2
  q140 := (7 LOR 3) < 2
  q141 := (7 LOR 3) > 2
  q142 := (7 LOR 3) <= 2
  q143 := (7 LOR 3) >= 2
  q144 := (7 LXOR 3) + 2
  q145 := (7 LXOR 3) - 2
  q146 := (7 LXOR 3) * 2
  q147 := (7 LXOR 3) / 2
  q148 := (7 LXOR 3) MOD 2
  q149 := (7 LXOR 3) SHL 2
  q150 := (7 LXOR 3) SHR 2
  q151 := (7 LXOR 3) LAND 2
  q152 := (7 LXOR 3) LOR 2
  q153 := (7 LXOR 3) LXOR 2
  q154 := (7 LXOR 3) = 2
  q155 := (7 LXOR 3) <> 2
  q156 := (7 LXOR 3) < 2
  q157 := (7 LXOR 3) > 2
  q158 := (7 LXOR 3) <= 2
  q159 := (7 LXOR 3) >= 2
  q160 := (7 = 3) + 2
  q161 := (7 = 3) - 2
  q162 := (7 = 3) * 2
  q163 := (7 = 3) / 2
  q164 := (7 = 3) MOD 2
  q165 := (7 = 3) SHL 2
  q166 := (7 = 3) SHR 2
  q167 := (7 = 3) LAND 2
  q168 := (7 = 3) LOR 2
  q169 := (7 = 3) LXOR 2
  q170 := (7 = 3) = 2
  q171 := (7 = 3) <> 2
  q172 := (7 = 3) < 2
  q173 := (7 = 3) > 2
  q174 := (7 = 3) <= 2
  q175 := (7 = 3) >= 2
  q176 := (7 <> 3) + 2
  q177 := (7 <> 3) - 2
  q178 := (7 <> 3) * 2
  q179 := (7 <> 3) / 2
  q180 := (7 <> 3) MOD 2
  q181 := (7 <> 3) SHL 2
  q182 := (7 <> 3) SHR 2
  q183 := (7 <> 3) LAND 2
  q184 := (7 <> 3) LOR 2
  q185 := (7 <> 3) LXOR 2
  q186 := (7 <> 3) = 2
  q187 := (7 <> 3) <> 2
  q188 := (7 <> 3) < 2
  q189 := (7 <> 3) > 2
  q190 := (7 <> 3) <= 2
  q191 := (7 <> 3) >= 2
  q192 := (7 < 3) + 2
  q193 := (7 < 3) - 2
  q194 := (7 < 3) * 2
  q195 := (7 < 3) / 2
  q196 := (7 < 3) MOD 2
  q197 := (7 < 3) SHL 2
  q198 := (7 < 3) SHR 2
  q199 := (7 < 3) LAND 2
  q200 := (7 < 3) LOR 2
  q201 := (7 < 3) LXOR 2
  q202 := (7 < 3) = 2
  q203 := (7 < 3) <> 2
  q204 := (7 < 3) < 2
  q205 := (7 < 3) > 2
  q206 := (7 < 3) <= 2
  q207 := (7 < 3) >= 2
  q208 := (7 > 3) + 2
  q209 := (7 > 3) - 2
  q210 := (7 > 3) * 2
  q211 := (7 > 3) / 2
  q212 := (7 > 3) MOD 2
  q213 := (7 > 3) SHL 2
  q214 := (7 > 3) SHR 2
  q215 := (7 > 3) LAND 2
  q216 := (7 > 3) LOR 2
  q217 := (7 > 3) LXOR 2
  q218 := (7 > 3) = 2
  q219 := (7 > 3) <> 2
  q220 := (7 > 3) < 2
  q221 := (7 > 3) > 2
  q222 := (7 > 3) <= 2
  q223 := (7 > 3) >= 2
  q224 := (7 <= 3) + 2
  q225 := (7 <= 3) - 2
  q226 := (7 <= 3) * 2
  q227 := (7 <= 3) / 2
  q228 := (7 <= 3) MOD 2
  q229 := (7 <= 3) SHL 2
  q230 := (7 <= 3) SHR 2
  q231 := (7 <= 3) LAND 2
  q232 := (7 <= 3) LOR 2
  q233 := (7 <= 3) LXOR 2
  q234 := (7 <= 3) = 2
  q235 := (7 <= 3) <> 2
  q236 := (7 <= 3) < 2
  q237 := (7 <= 3) > 2
  q238 := (7 <= 3) <= 2
  q239 := (7 <= 3) >= 2
  q240 := (7 >= 3) + 2
  q241 := (7 >= 3) - 2
  q242 := (7 >= 3) * 2
  q243 := (7 >= 3) / 2
  q244 := (7 >= 3) MOD 2
  q245 := (7 >= 3) SHL 2
  q246 := (7 >= 3) SHR 2
  q247 := (7 >= 3) LAND 2
  q248 := (7 >= 3) LOR 2
  q249 := (7 >= 3) LXOR 2
  q250 := (7 >= 3) = 2
  q251 := (7 >= 3) <> 2
  q252 := (7 >= 3) < 2
  q253 := (7 >= 3) > 2
  q254 := (7 >= 3) <= 2
  q255 := (7 >= 3) >= 2
GLOBAL
  dA WORD
  dB ARRAY [3 WORD]
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ldl rr4,#u000
  ldl rr4,#u001
  ldl rr4,#u002
  ldl rr4,#u003
  ldl rr4,#u004
  ldl rr4,#u005
  ldl rr4,#u006
  ldl rr4,#u007
  ldl rr4,#u008
  ldl rr4,#u009
  ldl rr4,#u010
  ldl rr4,#u011
  ldl rr4,#u012
  ldl rr4,#u013
  ldl rr4,#u014
  ldl rr4,#u015
  ldl rr4,#u016
  ldl rr4,#u017
  ldl rr4,#u018
  ldl rr4,#u019
  ldl rr4,#u020
  ldl rr4,#u021
  ldl rr4,#u022
  ldl rr4,#u023
  ldl rr4,#u024
  ldl rr4,#u025
  ldl rr4,#u026
  ldl rr4,#u027
  ldl rr4,#u028
  ldl rr4,#u029
  ldl rr4,#u030
  ldl rr4,#u031
  ldl rr4,#u032
  ldl rr4,#u033
  ldl rr4,#u034
  ldl rr4,#u035
  ldl rr4,#u036
  ldl rr4,#u037
  ldl rr4,#u038
  ldl rr4,#u039
  ldl rr4,#u040
  ldl rr4,#u041
  ldl rr4,#u042
  ldl rr4,#u043
  ldl rr4,#u044
  ldl rr4,#u045
  ldl rr4,#u046
  ldl rr4,#u047
  ldl rr4,#u048
  ldl rr4,#u049
  ldl rr4,#u050
  ldl rr4,#u051
  ldl rr4,#u052
  ldl rr4,#u053
  ldl rr4,#u054
  ldl rr4,#u055
  ldl rr4,#u056
  ldl rr4,#u057
  ldl rr4,#u058
  ldl rr4,#u059
  ldl rr4,#u060
  ldl rr4,#u061
  ldl rr4,#u062
  ldl rr4,#u063
  ldl rr4,#u064
  ldl rr4,#u065
  ldl rr4,#u066
  ldl rr4,#u067
  ldl rr4,#u068
  ldl rr4,#u069
  ldl rr4,#u070
  ldl rr4,#u071
  ldl rr4,#u072
  ldl rr4,#u073
  ldl rr4,#u074
  ldl rr4,#u075
  ldl rr4,#u076
  ldl rr4,#u077
  ldl rr4,#u078
  ldl rr4,#u079
  ldl rr4,#u080
  ldl rr4,#u081
  ldl rr4,#u082
  ldl rr4,#u083
  ldl rr4,#u084
  ldl rr4,#u085
  ldl rr4,#u086
  ldl rr4,#u087
  ldl rr4,#u088
  ldl rr4,#u089
  ldl rr4,#u090
  ldl rr4,#u091
  ldl rr4,#u092
  ldl rr4,#u093
  ldl rr4,#u094
  ldl rr4,#u095
  ldl rr4,#u096
  ldl rr4,#u097
  ldl rr4,#u098
  ldl rr4,#u099
  ldl rr4,#u100
  ldl rr4,#u101
  ldl rr4,#u102
  ldl rr4,#u103
  ldl rr4,#u104
  ldl rr4,#u105
  ldl rr4,#u106
  ldl rr4,#u107
  ldl rr4,#u108
  ldl rr4,#u109
  ldl rr4,#u110
  ldl rr4,#u111
  ldl rr4,#u112
  ldl rr4,#u113
  ldl rr4,#u114
  ldl rr4,#u115
  ldl rr4,#u116
  ldl rr4,#u117
  ldl rr4,#u118
  ldl rr4,#u119
  ldl rr4,#u120
  ldl rr4,#u121
  ldl rr4,#u122
  ldl rr4,#u123
  ldl rr4,#u124
  ldl rr4,#p000
  ldl rr4,#p001
  ldl rr4,#p002
  ldl rr4,#p003
  ldl rr4,#p004
  ldl rr4,#p005
  ldl rr4,#p006
  ldl rr4,#p007
  ldl rr4,#p008
  ldl rr4,#p009
  ldl rr4,#p010
  ldl rr4,#p011
  ldl rr4,#p012
  ldl rr4,#p013
  ldl rr4,#p014
  ldl rr4,#p015
  ldl rr4,#p016
  ldl rr4,#p017
  ldl rr4,#p018
  ldl rr4,#p019
  ldl rr4,#p020
  ldl rr4,#p021
  ldl rr4,#p022
  ldl rr4,#p023
  ldl rr4,#p024
  ldl rr4,#p025
  ldl rr4,#p026
  ldl rr4,#p027
  ldl rr4,#p028
  ldl rr4,#p029
  ldl rr4,#p030
  ldl rr4,#p031
  ldl rr4,#p032
  ldl rr4,#p033
  ldl rr4,#p034
  ldl rr4,#p035
  ldl rr4,#p036
  ldl rr4,#p037
  ldl rr4,#p038
  ldl rr4,#p039
  ldl rr4,#p040
  ldl rr4,#p041
  ldl rr4,#p042
  ldl rr4,#p043
  ldl rr4,#p044
  ldl rr4,#p045
  ldl rr4,#p046
  ldl rr4,#p047
  ldl rr4,#p048
  ldl rr4,#p049
  ldl rr4,#p050
  ldl rr4,#p051
  ldl rr4,#p052
  ldl rr4,#p053
  ldl rr4,#p054
  ldl rr4,#p055
  ldl rr4,#p056
  ldl rr4,#p057
  ldl rr4,#p058
  ldl rr4,#p059
  ldl rr4,#p060
  ldl rr4,#p061
  ldl rr4,#p062
  ldl rr4,#p063
  ldl rr4,#p064
  ldl rr4,#p065
  ldl rr4,#p066
  ldl rr4,#p067
  ldl rr4,#p068
  ldl rr4,#p069
  ldl rr4,#p070
  ldl rr4,#p071
  ldl rr4,#p072
  ldl rr4,#p073
  ldl rr4,#p074
  ldl rr4,#p075
  ldl rr4,#p076
  ldl rr4,#p077
  ldl rr4,#p078
  ldl rr4,#p079
  ldl rr4,#p080
  ldl rr4,#p081
  ldl rr4,#p082
  ldl rr4,#p083
  ldl rr4,#p084
  ldl rr4,#p085
  ldl rr4,#p086
  ldl rr4,#p087
  ldl rr4,#p088
  ldl rr4,#p089
  ldl rr4,#p090
  ldl rr4,#p091
  ldl rr4,#p092
  ldl rr4,#p093
  ldl rr4,#p094
  ldl rr4,#p095
  ldl rr4,#p096
  ldl rr4,#p097
  ldl rr4,#p098
  ldl rr4,#p099
  ldl rr4,#p100
  ldl rr4,#p101
  ldl rr4,#p102
  ldl rr4,#p103
  ldl rr4,#p104
  ldl rr4,#p105
  ldl rr4,#p106
  ldl rr4,#p107
  ldl rr4,#p108
  ldl rr4,#p109
  ldl rr4,#p110
  ldl rr4,#p111
  ldl rr4,#p112
  ldl rr4,#p113
  ldl rr4,#p114
  ldl rr4,#p115
  ldl rr4,#p116
  ldl rr4,#p117
  ldl rr4,#p118
  ldl rr4,#p119
  ldl rr4,#p120
  ldl rr4,#p121
  ldl rr4,#p122
  ldl rr4,#p123
  ldl rr4,#p124
  ldl rr4,#p125
  ldl rr4,#p126
  ldl rr4,#p127
  ldl rr4,#p128
  ldl rr4,#p129
  ldl rr4,#p130
  ldl rr4,#p131
  ldl rr4,#p132
  ldl rr4,#p133
  ldl rr4,#p134
  ldl rr4,#p135
  ldl rr4,#p136
  ldl rr4,#p137
  ldl rr4,#p138
  ldl rr4,#p139
  ldl rr4,#p140
  ldl rr4,#p141
  ldl rr4,#p142
  ldl rr4,#p143
  ldl rr4,#p144
  ldl rr4,#p145
  ldl rr4,#p146
  ldl rr4,#p147
  ldl rr4,#p148
  ldl rr4,#p149
  ldl rr4,#p150
  ldl rr4,#p151
  ldl rr4,#p152
  ldl rr4,#p153
  ldl rr4,#p154
  ldl rr4,#p155
  ldl rr4,#p156
  ldl rr4,#p157
  ldl rr4,#p158
  ldl rr4,#p159
  ldl rr4,#p160
  ldl rr4,#p161
  ldl rr4,#p162
  ldl rr4,#p163
  ldl rr4,#p164
  ldl rr4,#p165
  ldl rr4,#p166
  ldl rr4,#p167
  ldl rr4,#p168
  ldl rr4,#p169
  ldl rr4,#p170
  ldl rr4,#p171
  ldl rr4,#p172
  ldl rr4,#p173
  ldl rr4,#p174
  ldl rr4,#p175
  ldl rr4,#p176
  ldl rr4,#p177
  ldl rr4,#p178
  ldl rr4,#p179
  ldl rr4,#p180
  ldl rr4,#p181
  ldl rr4,#p182
  ldl rr4,#p183
  ldl rr4,#p184
  ldl rr4,#p185
  ldl rr4,#p186
  ldl rr4,#p187
  ldl rr4,#p188
  ldl rr4,#p189
  ldl rr4,#p190
  ldl rr4,#p191
  ldl rr4,#p192
  ldl rr4,#p193
  ldl rr4,#p194
  ldl rr4,#p195
  ldl rr4,#p196
  ldl rr4,#p197
  ldl rr4,#p198
  ldl rr4,#p199
  ldl rr4,#p200
  ldl rr4,#p201
  ldl rr4,#p202
  ldl rr4,#p203
  ldl rr4,#p204
  ldl rr4,#p205
  ldl rr4,#p206
  ldl rr4,#p207
  ldl rr4,#p208
  ldl rr4,#p209
  ldl rr4,#p210
  ldl rr4,#p211
  ldl rr4,#p212
  ldl rr4,#p213
  ldl rr4,#p214
  ldl rr4,#p215
  ldl rr4,#p216
  ldl rr4,#p217
  ldl rr4,#p218
  ldl rr4,#p219
  ldl rr4,#p220
  ldl rr4,#p221
  ldl rr4,#p222
  ldl rr4,#p223
  ldl rr4,#p224
  ldl rr4,#p225
  ldl rr4,#p226
  ldl rr4,#p227
  ldl rr4,#p228
  ldl rr4,#p229
  ldl rr4,#p230
  ldl rr4,#p231
  ldl rr4,#p232
  ldl rr4,#p233
  ldl rr4,#p234
  ldl rr4,#p235
  ldl rr4,#p236
  ldl rr4,#p237
  ldl rr4,#p238
  ldl rr4,#p239
  ldl rr4,#p240
  ldl rr4,#p241
  ldl rr4,#p242
  ldl rr4,#p243
  ldl rr4,#p244
  ldl rr4,#p245
  ldl rr4,#p246
  ldl rr4,#p247
  ldl rr4,#p248
  ldl rr4,#p249
  ldl rr4,#p250
  ldl rr4,#p251
  ldl rr4,#p252
  ldl rr4,#p253
  ldl rr4,#p254
  ldl rr4,#p255
  ldl rr4,#q000
  ldl rr4,#q001
  ldl rr4,#q002
  ldl rr4,#q003
  ldl rr4,#q004
  ldl rr4,#q005
  ldl rr4,#q006
  ldl rr4,#q007
  ldl rr4,#q008
  ldl rr4,#q009
  ldl rr4,#q010
  ldl rr4,#q011
  ldl rr4,#q012
  ldl rr4,#q013
  ldl rr4,#q014
  ldl rr4,#q015
  ldl rr4,#q016
  ldl rr4,#q017
  ldl rr4,#q018
  ldl rr4,#q019
  ldl rr4,#q020
  ldl rr4,#q021
  ldl rr4,#q022
  ldl rr4,#q023
  ldl rr4,#q024
  ldl rr4,#q025
  ldl rr4,#q026
  ldl rr4,#q027
  ldl rr4,#q028
  ldl rr4,#q029
  ldl rr4,#q030
  ldl rr4,#q031
  ldl rr4,#q032
  ldl rr4,#q033
  ldl rr4,#q034
  ldl rr4,#q035
  ldl rr4,#q036
  ldl rr4,#q037
  ldl rr4,#q038
  ldl rr4,#q039
  ldl rr4,#q040
  ldl rr4,#q041
  ldl rr4,#q042
  ldl rr4,#q043
  ldl rr4,#q044
  ldl rr4,#q045
  ldl rr4,#q046
  ldl rr4,#q047
  ldl rr4,#q048
  ldl rr4,#q049
  ldl rr4,#q050
  ldl rr4,#q051
  ldl rr4,#q052
  ldl rr4,#q053
  ldl rr4,#q054
  ldl rr4,#q055
  ldl rr4,#q056
  ldl rr4,#q057
  ldl rr4,#q058
  ldl rr4,#q059
  ldl rr4,#q060
  ldl rr4,#q061
  ldl rr4,#q062
  ldl rr4,#q063
  ldl rr4,#q064
  ldl rr4,#q065
  ldl rr4,#q066
  ldl rr4,#q067
  ldl rr4,#q068
  ldl rr4,#q069
  ldl rr4,#q070
  ldl rr4,#q071
  ldl rr4,#q072
  ldl rr4,#q073
  ldl rr4,#q074
  ldl rr4,#q075
  ldl rr4,#q076
  ldl rr4,#q077
  ldl rr4,#q078
  ldl rr4,#q079
  ldl rr4,#q080
  ldl rr4,#q081
  ldl rr4,#q082
  ldl rr4,#q083
  ldl rr4,#q084
  ldl rr4,#q085
  ldl rr4,#q086
  ldl rr4,#q087
  ldl rr4,#q088
  ldl rr4,#q089
  ldl rr4,#q090
  ldl rr4,#q091
  ldl rr4,#q092
  ldl rr4,#q093
  ldl rr4,#q094
  ldl rr4,#q095
  ldl rr4,#q096
  ldl rr4,#q097
  ldl rr4,#q098
  ldl rr4,#q099
  ldl rr4,#q100
  ldl rr4,#q101
  ldl rr4,#q102
  ldl rr4,#q103
  ldl rr4,#q104
  ldl rr4,#q105
  ldl rr4,#q106
  ldl rr4,#q107
  ldl rr4,#q108
  ldl rr4,#q109
  ldl rr4,#q110
  ldl rr4,#q111
  ldl rr4,#q112
  ldl rr4,#q113
  ldl rr4,#q114
  ldl rr4,#q115
  ldl rr4,#q116
  ldl rr4,#q117
  ldl rr4,#q118
  ldl rr4,#q119
  ldl rr4,#q120
  ldl rr4,#q121
  ldl rr4,#q122
  ldl rr4,#q123
  ldl rr4,#q124
  ldl rr4,#q125
  ldl rr4,#q126
  ldl rr4,#q127
  ldl rr4,#q128
  ldl rr4,#q129
  ldl rr4,#q130
  ldl rr4,#q131
  ldl rr4,#q132
  ldl rr4,#q133
  ldl rr4,#q134
  ldl rr4,#q135
  ldl rr4,#q136
  ldl rr4,#q137
  ldl rr4,#q138
  ldl rr4,#q139
  ldl rr4,#q140
  ldl rr4,#q141
  ldl rr4,#q142
  ldl rr4,#q143
  ldl rr4,#q144
  ldl rr4,#q145
  ldl rr4,#q146
  ldl rr4,#q147
  ldl rr4,#q148
  ldl rr4,#q149
  ldl rr4,#q150
  ldl rr4,#q151
  ldl rr4,#q152
  ldl rr4,#q153
  ldl rr4,#q154
  ldl rr4,#q155
  ldl rr4,#q156
  ldl rr4,#q157
  ldl rr4,#q158
  ldl rr4,#q159
  ldl rr4,#q160
  ldl rr4,#q161
  ldl rr4,#q162
  ldl rr4,#q163
  ldl rr4,#q164
  ldl rr4,#q165
  ldl rr4,#q166
  ldl rr4,#q167
  ldl rr4,#q168
  ldl rr4,#q169
  ldl rr4,#q170
  ldl rr4,#q171
  ldl rr4,#q172
  ldl rr4,#q173
  ldl rr4,#q174
  ldl rr4,#q175
  ldl rr4,#q176
  ldl rr4,#q177
  ldl rr4,#q178
  ldl rr4,#q179
  ldl rr4,#q180
  ldl rr4,#q181
  ldl rr4,#q182
  ldl rr4,#q183
  ldl rr4,#q184
  ldl rr4,#q185
  ldl rr4,#q186
  ldl rr4,#q187
  ldl rr4,#q188
  ldl rr4,#q189
  ldl rr4,#q190
  ldl rr4,#q191
  ldl rr4,#q192
  ldl rr4,#q193
  ldl rr4,#q194
  ldl rr4,#q195
  ldl rr4,#q196
  ldl rr4,#q197
  ldl rr4,#q198
  ldl rr4,#q199
  ldl rr4,#q200
  ldl rr4,#q201
  ldl rr4,#q202
  ldl rr4,#q203
  ldl rr4,#q204
  ldl rr4,#q205
  ldl rr4,#q206
  ldl rr4,#q207
  ldl rr4,#q208
  ldl rr4,#q209
  ldl rr4,#q210
  ldl rr4,#q211
  ldl rr4,#q212
  ldl rr4,#q213
  ldl rr4,#q214
  ldl rr4,#q215
  ldl rr4,#q216
  ldl rr4,#q217
  ldl rr4,#q218
  ldl rr4,#q219
  ldl rr4,#q220
  ldl rr4,#q221
  ldl rr4,#q222
  ldl rr4,#q223
  ldl rr4,#q224
  ldl rr4,#q225
  ldl rr4,#q226
  ldl rr4,#q227
  ldl rr4,#q228
  ldl rr4,#q229
  ldl rr4,#q230
  ldl rr4,#q231
  ldl rr4,#q232
  ldl rr4,#q233
  ldl rr4,#q234
  ldl rr4,#q235
  ldl rr4,#q236
  ldl rr4,#q237
  ldl rr4,#q238
  ldl rr4,#q239
  ldl rr4,#q240
  ldl rr4,#q241
  ldl rr4,#q242
  ldl rr4,#q243
  ldl rr4,#q244
  ldl rr4,#q245
  ldl rr4,#q246
  ldl rr4,#q247
  ldl rr4,#q248
  ldl rr4,#q249
  ldl rr4,#q250
  ldl rr4,#q251
  ldl rr4,#q252
  ldl rr4,#q253
  ldl rr4,#q254
  ldl rr4,#q255
fwd:
  ret
END tproc
GLOBAL
  dZ WORD
END t

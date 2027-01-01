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
  c000 := 0 > 0
  c001 := 0 > 1
  c002 := 0 > 5
  c003 := 0 > -5
  c004 := 0 > %7F
  c005 := 0 > %FF
  c006 := 0 > %7FFF
  c007 := 0 > %FFFF
  c008 := 0 > %8000
  c009 := 0 > %12345678
  c010 := 0 > %FFFFFFFF
  c011 := 0 > 'A'
  c012 := 0 > 'AB'
  c013 := 0 > K
  c014 := 0 > KN
  c015 := 0 > SIZEOF REC
  c016 := 0 > xdat
  c017 := 0 > other
  c018 := 0 > 33
  c019 := 0 > 16
  c020 := 0 > 32
  c021 := 0 > dA
  c022 := 0 > dB
  c023 := 0 > dZ
  c024 := 0 > SIZEOF dB
  c025 := 1 > 0
  c026 := 1 > 1
  c027 := 1 > 5
  c028 := 1 > -5
  c029 := 1 > %7F
  c030 := 1 > %FF
  c031 := 1 > %7FFF
  c032 := 1 > %FFFF
  c033 := 1 > %8000
  c034 := 1 > %12345678
  c035 := 1 > %FFFFFFFF
  c036 := 1 > 'A'
  c037 := 1 > 'AB'
  c038 := 1 > K
  c039 := 1 > KN
  c040 := 1 > SIZEOF REC
  c041 := 1 > xdat
  c042 := 1 > other
  c043 := 1 > 33
  c044 := 1 > 16
  c045 := 1 > 32
  c046 := 1 > dA
  c047 := 1 > dB
  c048 := 1 > dZ
  c049 := 1 > SIZEOF dB
  c050 := 5 > 0
  c051 := 5 > 1
  c052 := 5 > 5
  c053 := 5 > -5
  c054 := 5 > %7F
  c055 := 5 > %FF
  c056 := 5 > %7FFF
  c057 := 5 > %FFFF
  c058 := 5 > %8000
  c059 := 5 > %12345678
  c060 := 5 > %FFFFFFFF
  c061 := 5 > 'A'
  c062 := 5 > 'AB'
  c063 := 5 > K
  c064 := 5 > KN
  c065 := 5 > SIZEOF REC
  c066 := 5 > xdat
  c067 := 5 > other
  c068 := 5 > 33
  c069 := 5 > 16
  c070 := 5 > 32
  c071 := 5 > dA
  c072 := 5 > dB
  c073 := 5 > dZ
  c074 := 5 > SIZEOF dB
  c075 := -5 > 0
  c076 := -5 > 1
  c077 := -5 > 5
  c078 := -5 > -5
  c079 := -5 > %7F
  c080 := -5 > %FF
  c081 := -5 > %7FFF
  c082 := -5 > %FFFF
  c083 := -5 > %8000
  c084 := -5 > %12345678
  c085 := -5 > %FFFFFFFF
  c086 := -5 > 'A'
  c087 := -5 > 'AB'
  c088 := -5 > K
  c089 := -5 > KN
  c090 := -5 > SIZEOF REC
  c091 := -5 > xdat
  c092 := -5 > other
  c093 := -5 > 33
  c094 := -5 > 16
  c095 := -5 > 32
  c096 := -5 > dA
  c097 := -5 > dB
  c098 := -5 > dZ
  c099 := -5 > SIZEOF dB
  c100 := %7F > 0
  c101 := %7F > 1
  c102 := %7F > 5
  c103 := %7F > -5
  c104 := %7F > %7F
  c105 := %7F > %FF
  c106 := %7F > %7FFF
  c107 := %7F > %FFFF
  c108 := %7F > %8000
  c109 := %7F > %12345678
  c110 := %7F > %FFFFFFFF
  c111 := %7F > 'A'
  c112 := %7F > 'AB'
  c113 := %7F > K
  c114 := %7F > KN
  c115 := %7F > SIZEOF REC
  c116 := %7F > xdat
  c117 := %7F > other
  c118 := %7F > 33
  c119 := %7F > 16
  c120 := %7F > 32
  c121 := %7F > dA
  c122 := %7F > dB
  c123 := %7F > dZ
  c124 := %7F > SIZEOF dB
  c125 := %FF > 0
  c126 := %FF > 1
  c127 := %FF > 5
  c128 := %FF > -5
  c129 := %FF > %7F
  c130 := %FF > %FF
  c131 := %FF > %7FFF
  c132 := %FF > %FFFF
  c133 := %FF > %8000
  c134 := %FF > %12345678
  c135 := %FF > %FFFFFFFF
  c136 := %FF > 'A'
  c137 := %FF > 'AB'
  c138 := %FF > K
  c139 := %FF > KN
  c140 := %FF > SIZEOF REC
  c141 := %FF > xdat
  c142 := %FF > other
  c143 := %FF > 33
  c144 := %FF > 16
  c145 := %FF > 32
  c146 := %FF > dA
  c147 := %FF > dB
  c148 := %FF > dZ
  c149 := %FF > SIZEOF dB
  c150 := %7FFF > 0
  c151 := %7FFF > 1
  c152 := %7FFF > 5
  c153 := %7FFF > -5
  c154 := %7FFF > %7F
  c155 := %7FFF > %FF
  c156 := %7FFF > %7FFF
  c157 := %7FFF > %FFFF
  c158 := %7FFF > %8000
  c159 := %7FFF > %12345678
  c160 := %7FFF > %FFFFFFFF
  c161 := %7FFF > 'A'
  c162 := %7FFF > 'AB'
  c163 := %7FFF > K
  c164 := %7FFF > KN
  c165 := %7FFF > SIZEOF REC
  c166 := %7FFF > xdat
  c167 := %7FFF > other
  c168 := %7FFF > 33
  c169 := %7FFF > 16
  c170 := %7FFF > 32
  c171 := %7FFF > dA
  c172 := %7FFF > dB
  c173 := %7FFF > dZ
  c174 := %7FFF > SIZEOF dB
  c175 := %FFFF > 0
  c176 := %FFFF > 1
  c177 := %FFFF > 5
  c178 := %FFFF > -5
  c179 := %FFFF > %7F
  c180 := %FFFF > %FF
  c181 := %FFFF > %7FFF
  c182 := %FFFF > %FFFF
  c183 := %FFFF > %8000
  c184 := %FFFF > %12345678
  c185 := %FFFF > %FFFFFFFF
  c186 := %FFFF > 'A'
  c187 := %FFFF > 'AB'
  c188 := %FFFF > K
  c189 := %FFFF > KN
  c190 := %FFFF > SIZEOF REC
  c191 := %FFFF > xdat
  c192 := %FFFF > other
  c193 := %FFFF > 33
  c194 := %FFFF > 16
  c195 := %FFFF > 32
  c196 := %FFFF > dA
  c197 := %FFFF > dB
  c198 := %FFFF > dZ
  c199 := %FFFF > SIZEOF dB
  c200 := %8000 > 0
  c201 := %8000 > 1
  c202 := %8000 > 5
  c203 := %8000 > -5
  c204 := %8000 > %7F
  c205 := %8000 > %FF
  c206 := %8000 > %7FFF
  c207 := %8000 > %FFFF
  c208 := %8000 > %8000
  c209 := %8000 > %12345678
  c210 := %8000 > %FFFFFFFF
  c211 := %8000 > 'A'
  c212 := %8000 > 'AB'
  c213 := %8000 > K
  c214 := %8000 > KN
  c215 := %8000 > SIZEOF REC
  c216 := %8000 > xdat
  c217 := %8000 > other
  c218 := %8000 > 33
  c219 := %8000 > 16
  c220 := %8000 > 32
  c221 := %8000 > dA
  c222 := %8000 > dB
  c223 := %8000 > dZ
  c224 := %8000 > SIZEOF dB
  c225 := %12345678 > 0
  c226 := %12345678 > 1
  c227 := %12345678 > 5
  c228 := %12345678 > -5
  c229 := %12345678 > %7F
  c230 := %12345678 > %FF
  c231 := %12345678 > %7FFF
  c232 := %12345678 > %FFFF
  c233 := %12345678 > %8000
  c234 := %12345678 > %12345678
  c235 := %12345678 > %FFFFFFFF
  c236 := %12345678 > 'A'
  c237 := %12345678 > 'AB'
  c238 := %12345678 > K
  c239 := %12345678 > KN
  c240 := %12345678 > SIZEOF REC
  c241 := %12345678 > xdat
  c242 := %12345678 > other
  c243 := %12345678 > 33
  c244 := %12345678 > 16
  c245 := %12345678 > 32
  c246 := %12345678 > dA
  c247 := %12345678 > dB
  c248 := %12345678 > dZ
  c249 := %12345678 > SIZEOF dB
  c250 := %FFFFFFFF > 0
  c251 := %FFFFFFFF > 1
  c252 := %FFFFFFFF > 5
  c253 := %FFFFFFFF > -5
  c254 := %FFFFFFFF > %7F
  c255 := %FFFFFFFF > %FF
  c256 := %FFFFFFFF > %7FFF
  c257 := %FFFFFFFF > %FFFF
  c258 := %FFFFFFFF > %8000
  c259 := %FFFFFFFF > %12345678
  c260 := %FFFFFFFF > %FFFFFFFF
  c261 := %FFFFFFFF > 'A'
  c262 := %FFFFFFFF > 'AB'
  c263 := %FFFFFFFF > K
  c264 := %FFFFFFFF > KN
  c265 := %FFFFFFFF > SIZEOF REC
  c266 := %FFFFFFFF > xdat
  c267 := %FFFFFFFF > other
  c268 := %FFFFFFFF > 33
  c269 := %FFFFFFFF > 16
  c270 := %FFFFFFFF > 32
  c271 := %FFFFFFFF > dA
  c272 := %FFFFFFFF > dB
  c273 := %FFFFFFFF > dZ
  c274 := %FFFFFFFF > SIZEOF dB
  c275 := 'A' > 0
  c276 := 'A' > 1
  c277 := 'A' > 5
  c278 := 'A' > -5
  c279 := 'A' > %7F
  c280 := 'A' > %FF
  c281 := 'A' > %7FFF
  c282 := 'A' > %FFFF
  c283 := 'A' > %8000
  c284 := 'A' > %12345678
  c285 := 'A' > %FFFFFFFF
  c286 := 'A' > 'A'
  c287 := 'A' > 'AB'
  c288 := 'A' > K
  c289 := 'A' > KN
  c290 := 'A' > SIZEOF REC
  c291 := 'A' > xdat
  c292 := 'A' > other
  c293 := 'A' > 33
  c294 := 'A' > 16
  c295 := 'A' > 32
  c296 := 'A' > dA
  c297 := 'A' > dB
  c298 := 'A' > dZ
  c299 := 'A' > SIZEOF dB
  c300 := 'AB' > 0
  c301 := 'AB' > 1
  c302 := 'AB' > 5
  c303 := 'AB' > -5
  c304 := 'AB' > %7F
  c305 := 'AB' > %FF
  c306 := 'AB' > %7FFF
  c307 := 'AB' > %FFFF
  c308 := 'AB' > %8000
  c309 := 'AB' > %12345678
  c310 := 'AB' > %FFFFFFFF
  c311 := 'AB' > 'A'
  c312 := 'AB' > 'AB'
  c313 := 'AB' > K
  c314 := 'AB' > KN
  c315 := 'AB' > SIZEOF REC
  c316 := 'AB' > xdat
  c317 := 'AB' > other
  c318 := 'AB' > 33
  c319 := 'AB' > 16
  c320 := 'AB' > 32
  c321 := 'AB' > dA
  c322 := 'AB' > dB
  c323 := 'AB' > dZ
  c324 := 'AB' > SIZEOF dB
  c325 := K > 0
  c326 := K > 1
  c327 := K > 5
  c328 := K > -5
  c329 := K > %7F
  c330 := K > %FF
  c331 := K > %7FFF
  c332 := K > %FFFF
  c333 := K > %8000
  c334 := K > %12345678
  c335 := K > %FFFFFFFF
  c336 := K > 'A'
  c337 := K > 'AB'
  c338 := K > K
  c339 := K > KN
  c340 := K > SIZEOF REC
  c341 := K > xdat
  c342 := K > other
  c343 := K > 33
  c344 := K > 16
  c345 := K > 32
  c346 := K > dA
  c347 := K > dB
  c348 := K > dZ
  c349 := K > SIZEOF dB
  c350 := KN > 0
  c351 := KN > 1
  c352 := KN > 5
  c353 := KN > -5
  c354 := KN > %7F
  c355 := KN > %FF
  c356 := KN > %7FFF
  c357 := KN > %FFFF
  c358 := KN > %8000
  c359 := KN > %12345678
  c360 := KN > %FFFFFFFF
  c361 := KN > 'A'
  c362 := KN > 'AB'
  c363 := KN > K
  c364 := KN > KN
  c365 := KN > SIZEOF REC
  c366 := KN > xdat
  c367 := KN > other
  c368 := KN > 33
  c369 := KN > 16
  c370 := KN > 32
  c371 := KN > dA
  c372 := KN > dB
  c373 := KN > dZ
  c374 := KN > SIZEOF dB
  c375 := SIZEOF REC > 0
  c376 := SIZEOF REC > 1
  c377 := SIZEOF REC > 5
  c378 := SIZEOF REC > -5
  c379 := SIZEOF REC > %7F
  c380 := SIZEOF REC > %FF
  c381 := SIZEOF REC > %7FFF
  c382 := SIZEOF REC > %FFFF
  c383 := SIZEOF REC > %8000
  c384 := SIZEOF REC > %12345678
  c385 := SIZEOF REC > %FFFFFFFF
  c386 := SIZEOF REC > 'A'
  c387 := SIZEOF REC > 'AB'
  c388 := SIZEOF REC > K
  c389 := SIZEOF REC > KN
  c390 := SIZEOF REC > SIZEOF REC
  c391 := SIZEOF REC > xdat
  c392 := SIZEOF REC > other
  c393 := SIZEOF REC > 33
  c394 := SIZEOF REC > 16
  c395 := SIZEOF REC > 32
  c396 := SIZEOF REC > dA
  c397 := SIZEOF REC > dB
  c398 := SIZEOF REC > dZ
  c399 := SIZEOF REC > SIZEOF dB
  c400 := xdat > 0
  c401 := xdat > 1
  c402 := xdat > 5
  c403 := xdat > -5
  c404 := xdat > %7F
  c405 := xdat > %FF
  c406 := xdat > %7FFF
  c407 := xdat > %FFFF
  c408 := xdat > %8000
  c409 := xdat > %12345678
  c410 := xdat > %FFFFFFFF
  c411 := xdat > 'A'
  c412 := xdat > 'AB'
  c413 := xdat > K
  c414 := xdat > KN
  c415 := xdat > SIZEOF REC
  c416 := xdat > xdat
  c417 := xdat > other
  c418 := xdat > 33
  c419 := xdat > 16
  c420 := xdat > 32
  c421 := xdat > dA
  c422 := xdat > dB
  c423 := xdat > dZ
  c424 := xdat > SIZEOF dB
  c425 := other > 0
  c426 := other > 1
  c427 := other > 5
  c428 := other > -5
  c429 := other > %7F
  c430 := other > %FF
  c431 := other > %7FFF
  c432 := other > %FFFF
  c433 := other > %8000
  c434 := other > %12345678
  c435 := other > %FFFFFFFF
  c436 := other > 'A'
  c437 := other > 'AB'
  c438 := other > K
  c439 := other > KN
  c440 := other > SIZEOF REC
  c441 := other > xdat
  c442 := other > other
  c443 := other > 33
  c444 := other > 16
  c445 := other > 32
  c446 := other > dA
  c447 := other > dB
  c448 := other > dZ
  c449 := other > SIZEOF dB
  c450 := 33 > 0
  c451 := 33 > 1
  c452 := 33 > 5
  c453 := 33 > -5
  c454 := 33 > %7F
  c455 := 33 > %FF
  c456 := 33 > %7FFF
  c457 := 33 > %FFFF
  c458 := 33 > %8000
  c459 := 33 > %12345678
  c460 := 33 > %FFFFFFFF
  c461 := 33 > 'A'
  c462 := 33 > 'AB'
  c463 := 33 > K
  c464 := 33 > KN
  c465 := 33 > SIZEOF REC
  c466 := 33 > xdat
  c467 := 33 > other
  c468 := 33 > 33
  c469 := 33 > 16
  c470 := 33 > 32
  c471 := 33 > dA
  c472 := 33 > dB
  c473 := 33 > dZ
  c474 := 33 > SIZEOF dB
  c475 := 16 > 0
  c476 := 16 > 1
  c477 := 16 > 5
  c478 := 16 > -5
  c479 := 16 > %7F
  c480 := 16 > %FF
  c481 := 16 > %7FFF
  c482 := 16 > %FFFF
  c483 := 16 > %8000
  c484 := 16 > %12345678
  c485 := 16 > %FFFFFFFF
  c486 := 16 > 'A'
  c487 := 16 > 'AB'
  c488 := 16 > K
  c489 := 16 > KN
  c490 := 16 > SIZEOF REC
  c491 := 16 > xdat
  c492 := 16 > other
  c493 := 16 > 33
  c494 := 16 > 16
  c495 := 16 > 32
  c496 := 16 > dA
  c497 := 16 > dB
  c498 := 16 > dZ
  c499 := 16 > SIZEOF dB
  c500 := 32 > 0
  c501 := 32 > 1
  c502 := 32 > 5
  c503 := 32 > -5
  c504 := 32 > %7F
  c505 := 32 > %FF
  c506 := 32 > %7FFF
  c507 := 32 > %FFFF
  c508 := 32 > %8000
  c509 := 32 > %12345678
  c510 := 32 > %FFFFFFFF
  c511 := 32 > 'A'
  c512 := 32 > 'AB'
  c513 := 32 > K
  c514 := 32 > KN
  c515 := 32 > SIZEOF REC
  c516 := 32 > xdat
  c517 := 32 > other
  c518 := 32 > 33
  c519 := 32 > 16
  c520 := 32 > 32
  c521 := 32 > dA
  c522 := 32 > dB
  c523 := 32 > dZ
  c524 := 32 > SIZEOF dB
  c525 := dA > 0
  c526 := dA > 1
  c527 := dA > 5
  c528 := dA > -5
  c529 := dA > %7F
  c530 := dA > %FF
  c531 := dA > %7FFF
  c532 := dA > %FFFF
  c533 := dA > %8000
  c534 := dA > %12345678
  c535 := dA > %FFFFFFFF
  c536 := dA > 'A'
  c537 := dA > 'AB'
  c538 := dA > K
  c539 := dA > KN
  c540 := dA > SIZEOF REC
  c541 := dA > xdat
  c542 := dA > other
  c543 := dA > 33
  c544 := dA > 16
  c545 := dA > 32
  c546 := dA > dA
  c547 := dA > dB
  c548 := dA > dZ
  c549 := dA > SIZEOF dB
  c550 := dB > 0
  c551 := dB > 1
  c552 := dB > 5
  c553 := dB > -5
  c554 := dB > %7F
  c555 := dB > %FF
  c556 := dB > %7FFF
  c557 := dB > %FFFF
  c558 := dB > %8000
  c559 := dB > %12345678
  c560 := dB > %FFFFFFFF
  c561 := dB > 'A'
  c562 := dB > 'AB'
  c563 := dB > K
  c564 := dB > KN
  c565 := dB > SIZEOF REC
  c566 := dB > xdat
  c567 := dB > other
  c568 := dB > 33
  c569 := dB > 16
  c570 := dB > 32
  c571 := dB > dA
  c572 := dB > dB
  c573 := dB > dZ
  c574 := dB > SIZEOF dB
  c575 := dZ > 0
  c576 := dZ > 1
  c577 := dZ > 5
  c578 := dZ > -5
  c579 := dZ > %7F
  c580 := dZ > %FF
  c581 := dZ > %7FFF
  c582 := dZ > %FFFF
  c583 := dZ > %8000
  c584 := dZ > %12345678
  c585 := dZ > %FFFFFFFF
  c586 := dZ > 'A'
  c587 := dZ > 'AB'
  c588 := dZ > K
  c589 := dZ > KN
  c590 := dZ > SIZEOF REC
  c591 := dZ > xdat
  c592 := dZ > other
  c593 := dZ > 33
  c594 := dZ > 16
  c595 := dZ > 32
  c596 := dZ > dA
  c597 := dZ > dB
  c598 := dZ > dZ
  c599 := dZ > SIZEOF dB
  c600 := SIZEOF dB > 0
  c601 := SIZEOF dB > 1
  c602 := SIZEOF dB > 5
  c603 := SIZEOF dB > -5
  c604 := SIZEOF dB > %7F
  c605 := SIZEOF dB > %FF
  c606 := SIZEOF dB > %7FFF
  c607 := SIZEOF dB > %FFFF
  c608 := SIZEOF dB > %8000
  c609 := SIZEOF dB > %12345678
  c610 := SIZEOF dB > %FFFFFFFF
  c611 := SIZEOF dB > 'A'
  c612 := SIZEOF dB > 'AB'
  c613 := SIZEOF dB > K
  c614 := SIZEOF dB > KN
  c615 := SIZEOF dB > SIZEOF REC
  c616 := SIZEOF dB > xdat
  c617 := SIZEOF dB > other
  c618 := SIZEOF dB > 33
  c619 := SIZEOF dB > 16
  c620 := SIZEOF dB > 32
  c621 := SIZEOF dB > dA
  c622 := SIZEOF dB > dB
  c623 := SIZEOF dB > dZ
  c624 := SIZEOF dB > SIZEOF dB
GLOBAL
  dA WORD
  dB ARRAY [3 WORD]
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ldl rr4,#c000
  ldl rr4,#c001
  ldl rr4,#c002
  ldl rr4,#c003
  ldl rr4,#c004
  ldl rr4,#c005
  ldl rr4,#c006
  ldl rr4,#c007
  ldl rr4,#c008
  ldl rr4,#c009
  ldl rr4,#c010
  ldl rr4,#c011
  ldl rr4,#c012
  ldl rr4,#c013
  ldl rr4,#c014
  ldl rr4,#c015
  ldl rr4,#c016
  ldl rr4,#c017
  ldl rr4,#c018
  ldl rr4,#c019
  ldl rr4,#c020
  ldl rr4,#c021
  ldl rr4,#c022
  ldl rr4,#c023
  ldl rr4,#c024
  ldl rr4,#c025
  ldl rr4,#c026
  ldl rr4,#c027
  ldl rr4,#c028
  ldl rr4,#c029
  ldl rr4,#c030
  ldl rr4,#c031
  ldl rr4,#c032
  ldl rr4,#c033
  ldl rr4,#c034
  ldl rr4,#c035
  ldl rr4,#c036
  ldl rr4,#c037
  ldl rr4,#c038
  ldl rr4,#c039
  ldl rr4,#c040
  ldl rr4,#c041
  ldl rr4,#c042
  ldl rr4,#c043
  ldl rr4,#c044
  ldl rr4,#c045
  ldl rr4,#c046
  ldl rr4,#c047
  ldl rr4,#c048
  ldl rr4,#c049
  ldl rr4,#c050
  ldl rr4,#c051
  ldl rr4,#c052
  ldl rr4,#c053
  ldl rr4,#c054
  ldl rr4,#c055
  ldl rr4,#c056
  ldl rr4,#c057
  ldl rr4,#c058
  ldl rr4,#c059
  ldl rr4,#c060
  ldl rr4,#c061
  ldl rr4,#c062
  ldl rr4,#c063
  ldl rr4,#c064
  ldl rr4,#c065
  ldl rr4,#c066
  ldl rr4,#c067
  ldl rr4,#c068
  ldl rr4,#c069
  ldl rr4,#c070
  ldl rr4,#c071
  ldl rr4,#c072
  ldl rr4,#c073
  ldl rr4,#c074
  ldl rr4,#c075
  ldl rr4,#c076
  ldl rr4,#c077
  ldl rr4,#c078
  ldl rr4,#c079
  ldl rr4,#c080
  ldl rr4,#c081
  ldl rr4,#c082
  ldl rr4,#c083
  ldl rr4,#c084
  ldl rr4,#c085
  ldl rr4,#c086
  ldl rr4,#c087
  ldl rr4,#c088
  ldl rr4,#c089
  ldl rr4,#c090
  ldl rr4,#c091
  ldl rr4,#c092
  ldl rr4,#c093
  ldl rr4,#c094
  ldl rr4,#c095
  ldl rr4,#c096
  ldl rr4,#c097
  ldl rr4,#c098
  ldl rr4,#c099
  ldl rr4,#c100
  ldl rr4,#c101
  ldl rr4,#c102
  ldl rr4,#c103
  ldl rr4,#c104
  ldl rr4,#c105
  ldl rr4,#c106
  ldl rr4,#c107
  ldl rr4,#c108
  ldl rr4,#c109
  ldl rr4,#c110
  ldl rr4,#c111
  ldl rr4,#c112
  ldl rr4,#c113
  ldl rr4,#c114
  ldl rr4,#c115
  ldl rr4,#c116
  ldl rr4,#c117
  ldl rr4,#c118
  ldl rr4,#c119
  ldl rr4,#c120
  ldl rr4,#c121
  ldl rr4,#c122
  ldl rr4,#c123
  ldl rr4,#c124
  ldl rr4,#c125
  ldl rr4,#c126
  ldl rr4,#c127
  ldl rr4,#c128
  ldl rr4,#c129
  ldl rr4,#c130
  ldl rr4,#c131
  ldl rr4,#c132
  ldl rr4,#c133
  ldl rr4,#c134
  ldl rr4,#c135
  ldl rr4,#c136
  ldl rr4,#c137
  ldl rr4,#c138
  ldl rr4,#c139
  ldl rr4,#c140
  ldl rr4,#c141
  ldl rr4,#c142
  ldl rr4,#c143
  ldl rr4,#c144
  ldl rr4,#c145
  ldl rr4,#c146
  ldl rr4,#c147
  ldl rr4,#c148
  ldl rr4,#c149
  ldl rr4,#c150
  ldl rr4,#c151
  ldl rr4,#c152
  ldl rr4,#c153
  ldl rr4,#c154
  ldl rr4,#c155
  ldl rr4,#c156
  ldl rr4,#c157
  ldl rr4,#c158
  ldl rr4,#c159
  ldl rr4,#c160
  ldl rr4,#c161
  ldl rr4,#c162
  ldl rr4,#c163
  ldl rr4,#c164
  ldl rr4,#c165
  ldl rr4,#c166
  ldl rr4,#c167
  ldl rr4,#c168
  ldl rr4,#c169
  ldl rr4,#c170
  ldl rr4,#c171
  ldl rr4,#c172
  ldl rr4,#c173
  ldl rr4,#c174
  ldl rr4,#c175
  ldl rr4,#c176
  ldl rr4,#c177
  ldl rr4,#c178
  ldl rr4,#c179
  ldl rr4,#c180
  ldl rr4,#c181
  ldl rr4,#c182
  ldl rr4,#c183
  ldl rr4,#c184
  ldl rr4,#c185
  ldl rr4,#c186
  ldl rr4,#c187
  ldl rr4,#c188
  ldl rr4,#c189
  ldl rr4,#c190
  ldl rr4,#c191
  ldl rr4,#c192
  ldl rr4,#c193
  ldl rr4,#c194
  ldl rr4,#c195
  ldl rr4,#c196
  ldl rr4,#c197
  ldl rr4,#c198
  ldl rr4,#c199
  ldl rr4,#c200
  ldl rr4,#c201
  ldl rr4,#c202
  ldl rr4,#c203
  ldl rr4,#c204
  ldl rr4,#c205
  ldl rr4,#c206
  ldl rr4,#c207
  ldl rr4,#c208
  ldl rr4,#c209
  ldl rr4,#c210
  ldl rr4,#c211
  ldl rr4,#c212
  ldl rr4,#c213
  ldl rr4,#c214
  ldl rr4,#c215
  ldl rr4,#c216
  ldl rr4,#c217
  ldl rr4,#c218
  ldl rr4,#c219
  ldl rr4,#c220
  ldl rr4,#c221
  ldl rr4,#c222
  ldl rr4,#c223
  ldl rr4,#c224
  ldl rr4,#c225
  ldl rr4,#c226
  ldl rr4,#c227
  ldl rr4,#c228
  ldl rr4,#c229
  ldl rr4,#c230
  ldl rr4,#c231
  ldl rr4,#c232
  ldl rr4,#c233
  ldl rr4,#c234
  ldl rr4,#c235
  ldl rr4,#c236
  ldl rr4,#c237
  ldl rr4,#c238
  ldl rr4,#c239
  ldl rr4,#c240
  ldl rr4,#c241
  ldl rr4,#c242
  ldl rr4,#c243
  ldl rr4,#c244
  ldl rr4,#c245
  ldl rr4,#c246
  ldl rr4,#c247
  ldl rr4,#c248
  ldl rr4,#c249
  ldl rr4,#c250
  ldl rr4,#c251
  ldl rr4,#c252
  ldl rr4,#c253
  ldl rr4,#c254
  ldl rr4,#c255
  ldl rr4,#c256
  ldl rr4,#c257
  ldl rr4,#c258
  ldl rr4,#c259
  ldl rr4,#c260
  ldl rr4,#c261
  ldl rr4,#c262
  ldl rr4,#c263
  ldl rr4,#c264
  ldl rr4,#c265
  ldl rr4,#c266
  ldl rr4,#c267
  ldl rr4,#c268
  ldl rr4,#c269
  ldl rr4,#c270
  ldl rr4,#c271
  ldl rr4,#c272
  ldl rr4,#c273
  ldl rr4,#c274
  ldl rr4,#c275
  ldl rr4,#c276
  ldl rr4,#c277
  ldl rr4,#c278
  ldl rr4,#c279
  ldl rr4,#c280
  ldl rr4,#c281
  ldl rr4,#c282
  ldl rr4,#c283
  ldl rr4,#c284
  ldl rr4,#c285
  ldl rr4,#c286
  ldl rr4,#c287
  ldl rr4,#c288
  ldl rr4,#c289
  ldl rr4,#c290
  ldl rr4,#c291
  ldl rr4,#c292
  ldl rr4,#c293
  ldl rr4,#c294
  ldl rr4,#c295
  ldl rr4,#c296
  ldl rr4,#c297
  ldl rr4,#c298
  ldl rr4,#c299
  ldl rr4,#c300
  ldl rr4,#c301
  ldl rr4,#c302
  ldl rr4,#c303
  ldl rr4,#c304
  ldl rr4,#c305
  ldl rr4,#c306
  ldl rr4,#c307
  ldl rr4,#c308
  ldl rr4,#c309
  ldl rr4,#c310
  ldl rr4,#c311
  ldl rr4,#c312
  ldl rr4,#c313
  ldl rr4,#c314
  ldl rr4,#c315
  ldl rr4,#c316
  ldl rr4,#c317
  ldl rr4,#c318
  ldl rr4,#c319
  ldl rr4,#c320
  ldl rr4,#c321
  ldl rr4,#c322
  ldl rr4,#c323
  ldl rr4,#c324
  ldl rr4,#c325
  ldl rr4,#c326
  ldl rr4,#c327
  ldl rr4,#c328
  ldl rr4,#c329
  ldl rr4,#c330
  ldl rr4,#c331
  ldl rr4,#c332
  ldl rr4,#c333
  ldl rr4,#c334
  ldl rr4,#c335
  ldl rr4,#c336
  ldl rr4,#c337
  ldl rr4,#c338
  ldl rr4,#c339
  ldl rr4,#c340
  ldl rr4,#c341
  ldl rr4,#c342
  ldl rr4,#c343
  ldl rr4,#c344
  ldl rr4,#c345
  ldl rr4,#c346
  ldl rr4,#c347
  ldl rr4,#c348
  ldl rr4,#c349
  ldl rr4,#c350
  ldl rr4,#c351
  ldl rr4,#c352
  ldl rr4,#c353
  ldl rr4,#c354
  ldl rr4,#c355
  ldl rr4,#c356
  ldl rr4,#c357
  ldl rr4,#c358
  ldl rr4,#c359
  ldl rr4,#c360
  ldl rr4,#c361
  ldl rr4,#c362
  ldl rr4,#c363
  ldl rr4,#c364
  ldl rr4,#c365
  ldl rr4,#c366
  ldl rr4,#c367
  ldl rr4,#c368
  ldl rr4,#c369
  ldl rr4,#c370
  ldl rr4,#c371
  ldl rr4,#c372
  ldl rr4,#c373
  ldl rr4,#c374
  ldl rr4,#c375
  ldl rr4,#c376
  ldl rr4,#c377
  ldl rr4,#c378
  ldl rr4,#c379
  ldl rr4,#c380
  ldl rr4,#c381
  ldl rr4,#c382
  ldl rr4,#c383
  ldl rr4,#c384
  ldl rr4,#c385
  ldl rr4,#c386
  ldl rr4,#c387
  ldl rr4,#c388
  ldl rr4,#c389
  ldl rr4,#c390
  ldl rr4,#c391
  ldl rr4,#c392
  ldl rr4,#c393
  ldl rr4,#c394
  ldl rr4,#c395
  ldl rr4,#c396
  ldl rr4,#c397
  ldl rr4,#c398
  ldl rr4,#c399
  ldl rr4,#c400
  ldl rr4,#c401
  ldl rr4,#c402
  ldl rr4,#c403
  ldl rr4,#c404
  ldl rr4,#c405
  ldl rr4,#c406
  ldl rr4,#c407
  ldl rr4,#c408
  ldl rr4,#c409
  ldl rr4,#c410
  ldl rr4,#c411
  ldl rr4,#c412
  ldl rr4,#c413
  ldl rr4,#c414
  ldl rr4,#c415
  ldl rr4,#c416
  ldl rr4,#c417
  ldl rr4,#c418
  ldl rr4,#c419
  ldl rr4,#c420
  ldl rr4,#c421
  ldl rr4,#c422
  ldl rr4,#c423
  ldl rr4,#c424
  ldl rr4,#c425
  ldl rr4,#c426
  ldl rr4,#c427
  ldl rr4,#c428
  ldl rr4,#c429
  ldl rr4,#c430
  ldl rr4,#c431
  ldl rr4,#c432
  ldl rr4,#c433
  ldl rr4,#c434
  ldl rr4,#c435
  ldl rr4,#c436
  ldl rr4,#c437
  ldl rr4,#c438
  ldl rr4,#c439
  ldl rr4,#c440
  ldl rr4,#c441
  ldl rr4,#c442
  ldl rr4,#c443
  ldl rr4,#c444
  ldl rr4,#c445
  ldl rr4,#c446
  ldl rr4,#c447
  ldl rr4,#c448
  ldl rr4,#c449
  ldl rr4,#c450
  ldl rr4,#c451
  ldl rr4,#c452
  ldl rr4,#c453
  ldl rr4,#c454
  ldl rr4,#c455
  ldl rr4,#c456
  ldl rr4,#c457
  ldl rr4,#c458
  ldl rr4,#c459
  ldl rr4,#c460
  ldl rr4,#c461
  ldl rr4,#c462
  ldl rr4,#c463
  ldl rr4,#c464
  ldl rr4,#c465
  ldl rr4,#c466
  ldl rr4,#c467
  ldl rr4,#c468
  ldl rr4,#c469
  ldl rr4,#c470
  ldl rr4,#c471
  ldl rr4,#c472
  ldl rr4,#c473
  ldl rr4,#c474
  ldl rr4,#c475
  ldl rr4,#c476
  ldl rr4,#c477
  ldl rr4,#c478
  ldl rr4,#c479
  ldl rr4,#c480
  ldl rr4,#c481
  ldl rr4,#c482
  ldl rr4,#c483
  ldl rr4,#c484
  ldl rr4,#c485
  ldl rr4,#c486
  ldl rr4,#c487
  ldl rr4,#c488
  ldl rr4,#c489
  ldl rr4,#c490
  ldl rr4,#c491
  ldl rr4,#c492
  ldl rr4,#c493
  ldl rr4,#c494
  ldl rr4,#c495
  ldl rr4,#c496
  ldl rr4,#c497
  ldl rr4,#c498
  ldl rr4,#c499
  ldl rr4,#c500
  ldl rr4,#c501
  ldl rr4,#c502
  ldl rr4,#c503
  ldl rr4,#c504
  ldl rr4,#c505
  ldl rr4,#c506
  ldl rr4,#c507
  ldl rr4,#c508
  ldl rr4,#c509
  ldl rr4,#c510
  ldl rr4,#c511
  ldl rr4,#c512
  ldl rr4,#c513
  ldl rr4,#c514
  ldl rr4,#c515
  ldl rr4,#c516
  ldl rr4,#c517
  ldl rr4,#c518
  ldl rr4,#c519
  ldl rr4,#c520
  ldl rr4,#c521
  ldl rr4,#c522
  ldl rr4,#c523
  ldl rr4,#c524
  ldl rr4,#c525
  ldl rr4,#c526
  ldl rr4,#c527
  ldl rr4,#c528
  ldl rr4,#c529
  ldl rr4,#c530
  ldl rr4,#c531
  ldl rr4,#c532
  ldl rr4,#c533
  ldl rr4,#c534
  ldl rr4,#c535
  ldl rr4,#c536
  ldl rr4,#c537
  ldl rr4,#c538
  ldl rr4,#c539
  ldl rr4,#c540
  ldl rr4,#c541
  ldl rr4,#c542
  ldl rr4,#c543
  ldl rr4,#c544
  ldl rr4,#c545
  ldl rr4,#c546
  ldl rr4,#c547
  ldl rr4,#c548
  ldl rr4,#c549
  ldl rr4,#c550
  ldl rr4,#c551
  ldl rr4,#c552
  ldl rr4,#c553
  ldl rr4,#c554
  ldl rr4,#c555
  ldl rr4,#c556
  ldl rr4,#c557
  ldl rr4,#c558
  ldl rr4,#c559
  ldl rr4,#c560
  ldl rr4,#c561
  ldl rr4,#c562
  ldl rr4,#c563
  ldl rr4,#c564
  ldl rr4,#c565
  ldl rr4,#c566
  ldl rr4,#c567
  ldl rr4,#c568
  ldl rr4,#c569
  ldl rr4,#c570
  ldl rr4,#c571
  ldl rr4,#c572
  ldl rr4,#c573
  ldl rr4,#c574
  ldl rr4,#c575
  ldl rr4,#c576
  ldl rr4,#c577
  ldl rr4,#c578
  ldl rr4,#c579
  ldl rr4,#c580
  ldl rr4,#c581
  ldl rr4,#c582
  ldl rr4,#c583
  ldl rr4,#c584
  ldl rr4,#c585
  ldl rr4,#c586
  ldl rr4,#c587
  ldl rr4,#c588
  ldl rr4,#c589
  ldl rr4,#c590
  ldl rr4,#c591
  ldl rr4,#c592
  ldl rr4,#c593
  ldl rr4,#c594
  ldl rr4,#c595
  ldl rr4,#c596
  ldl rr4,#c597
  ldl rr4,#c598
  ldl rr4,#c599
  ldl rr4,#c600
  ldl rr4,#c601
  ldl rr4,#c602
  ldl rr4,#c603
  ldl rr4,#c604
  ldl rr4,#c605
  ldl rr4,#c606
  ldl rr4,#c607
  ldl rr4,#c608
  ldl rr4,#c609
  ldl rr4,#c610
  ldl rr4,#c611
  ldl rr4,#c612
  ldl rr4,#c613
  ldl rr4,#c614
  ldl rr4,#c615
  ldl rr4,#c616
  ldl rr4,#c617
  ldl rr4,#c618
  ldl rr4,#c619
  ldl rr4,#c620
  ldl rr4,#c621
  ldl rr4,#c622
  ldl rr4,#c623
  ldl rr4,#c624
fwd:
  ret
END tproc
GLOBAL
  dZ WORD
END t

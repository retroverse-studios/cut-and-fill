; The rooms, in room-number order. The kit starts in room 0.
RoomSlice  .byte SL_MENU, SL_VIEW
RoomInitLo .byte <(SeedInit-1), <(ViewInit-1)
RoomInitHi .byte >(SeedInit-1), >(ViewInit-1)
RoomWorkLo .byte <(SeedWork-1), <(ViewWork-1)
RoomWorkHi .byte >(SeedWork-1), >(ViewWork-1)
RoomKernLo .byte 0, <(CubeKern-1)
RoomKernHi .byte 0, >(CubeKern-1)

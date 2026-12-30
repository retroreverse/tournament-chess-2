#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   CHESS.H                                                               *
 *                                                                         *
 *   Tournament Chess II 5.00 for Worldgroup 3 (NT), by Tessier            *
 *   Technologies: constants and records of CHESS.C.  (TTICHS.H holds the  *
 *   message numbers that WGSMSX makes of TTICHS.MSG.)                     *
 *                                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   CHESS.H                                                               *
 *                                                                         *
 *   Tournament Chess II 5.00 for Worldgroup 3 (DOS), by Tessier           *
 *   Technologies: constants and records of CHESS.C.  (TTICHS.H holds the  *
 *   message numbers that WGSMSX makes of TTICHS.MSG.)                     *
 *                                                                         *
 ***************************************************************************/
#endif

#define APPID     "TTICHS"        /* application of the Windows client     */
#define KEYLEN    8               /* length of a key of the move file      */
#define MOVELEN   8               /* length of the last move, as text      */
#define WORDLEN   12              /* length of a move in the move file     */
#define DATELEN   10              /* length of a date or time              */
#define LINELEN   250             /* length of a line of talk              */
#define TEXTLEN   1024            /* length of a formatted text            */
#define LISTLEN   200             /* length of a list of user-ids          */
#define MAXFOUND  100             /* most games of list_games()            */
#define HIGHROWS  10              /* rows of the high score list           */

                                  /* fields of the client's records        */
#define CLUIDSIZ  29              /*   user-id                             */
#define CLDATE    8               /*   date or time                        */
#define CLLAST    7               /*   last move                           */
#define CLMOVE    10              /*   move in a list of moves             */
#define CLMOVES   160             /*   moves in it                         */
#define CLTEXT    150             /*   text of show_text()                 */

#define FDAEND    {CVTFLD_END,0,0,NULL}

                                  /* struct game board[column][row]        */
#define EMPTY     0
#define WPAWN     1
#define WROOK     2
#define WKNIGHT   3
#define WBISHOP   4
#define WQUEEN    5
#define WKING     6
#define BPAWN     11
#define BROOK     12
#define BKNIGHT   13
#define BBISHOP   14
#define BQUEEN    15
#define BKING     16

                                  /* struct game status                    */
#define WANTBLACK 1               /*   White waits for an opponent         */
#define PLAYING   2
#define OVER      3
#define WANTWHITE 10              /*   Black waits for an opponent         */

                                  /* struct game draw                      */
#define WHITEASKS 1               /*   White offers a draw                 */
#define BLACKASKS 2               /*   Black offers a draw                 */
#define AGREED    3

                                  /* struct session listing                */
#define USERGAMES 0               /*   games of list_user                  */
#define ALLGAMES  1
#define OWNGAMES  2               /*   his own, and those he can join      */

#define LISTING   4               /* struct session flags: a list runs     */

                                  /* substates; the first six are of a     */
                                  /*   game, its number is added           */
#define LISTFIRST 1               /*   the list shown on entry             */
#define LINEWHITE 1000            /*   lines, seen from White              */
#define FULLWHITE 2000            /*   full screen, seen from White        */
#define FULLBLACK 3000            /*   full screen, seen from Black        */
#define WAITWHITE 4000            /*   full screen covered by a list       */
#define WAITBLACK 5000            /*   the same, seen from Black           */
#define WAITEND   6000
#define SYSMENU   10000           /*   Sysop menu                          */
#define SYSUSER   10100           /*   which player to edit                */
#define SYSEDIT   10101           /*   what to change                      */
#define SYSRATING 10103           /*   the new values                      */
#define SYSWINS   10104
#define SYSLOSSES 10105
#define SYSDRAWS  10106
#define SYSFINISHED 10107
#define SYSGAMES  10108
#define SYSLOWEST 10109
#define SYSRESET  10400           /*   which game to end                   */
#define SYSLOGON  10500           /*   what a logon shows                  */

struct game {                     /* record of TTICHS2.DAT                 */
#ifdef GCWINNT
     SHORT number;                /*   key 0 (0 = the logon options)       */
#else
     int number;                  /*   key 0 (0 = the logon options)       */
#endif
     char white[UIDSIZ];          /*   key 1                               */
     char black[UIDSIZ];          /*   key 2                               */
#ifdef GCWINNT
     SHORT status;                /*   key 3                               */
#else
     int status;                  /*   key 3                               */
#endif
     char begun[DATELEN];
     char last_date[DATELEN];     /*   of the last move                    */
#ifdef GCWINNT
     SHORT board[8][8];           /*   [0][0] is a8                        */
     SHORT turn;                  /*   1 = Black                           */
     SHORT moves;                 /*   moves of White so far               */
     SHORT castled[2][2];         /*   1 = cannot castle [side][long,short]*/
     SHORT check[2];              /*   1 = in check                        */
#else
     int board[8][8];             /*   [0][0] is a8                        */
     int turn;                    /*   1 = Black                           */
     int moves;                   /*   moves of White so far               */
     int castled[2][2];           /*   1 = cannot castle [side][long,short]*/
     int check[2];                /*   1 = in check                        */
#endif
     char last_move[MOVELEN];
#ifdef GCWINNT
     SHORT passed[2][2];          /*   square a pawn jumped [side][col,row]*/
#else
     int passed[2][2];            /*   square a pawn jumped [side][col,row]*/
#endif
     char last_time[DATELEN];
#ifdef GCWINNT
     SHORT draw;
     SHORT unrated;
#else
     int draw;
     int unrated;
#endif
};

struct move {                     /* record of TTICMV2.DAT                 */
     char key[KEYLEN];            /*   key 0: game, 3 digits; number, 4    */
#ifdef GCWINNT
     SHORT game;
     SHORT number;
#else
     int game;
     int number;
#endif
     char white[WORDLEN];
     char black[WORDLEN];
};

struct player {                   /* record of TTICPL2.DAT                 */
     char userid[UIDSIZ];         /*   key 0                               */
#ifdef GCWINNT
     SHORT games;                 /*   games he is in                      */
#else
     int games;                   /*   games he is in                      */
#endif
     long rating;                 /*   key 1                               */
#ifdef GCWINNT
     SHORT wins;
     SHORT losses;
     SHORT draws;
     SHORT finished;
#else
     int wins;
     int losses;
     int draws;
     int finished;
#endif
     ULONG points;                /*   sum of the opponents' ratings       */
     ULONG lowest;                /*   the rating never falls below it     */
#ifdef GCWINNT
     SHORT announce;              /*   1 = is told of moves elsewhere      */
     SHORT ansi;
     SHORT scroll;                /*   1 = lines, 0 = full screen          */
     SHORT game;                  /*   game of the global commands         */
#else
     int announce;                /*   1 = is told of moves elsewhere      */
     int ansi;
     int scroll;                  /*   1 = lines, 0 = full screen          */
     int game;                    /*   game of the global commands         */
#endif
};

struct session {                  /* data of each user                     */
#ifdef GCWINNT
     SHORT game;                  /*   game he looks at                    */
     SHORT unused2;
     SHORT side;                  /*   1 = sees the board from Black       */
     SHORT unused6;
#else
     int game;                    /*   game he looks at                    */
     int unused2;
     int side;                    /*   1 = sees the board from Black       */
     int unused6;
#endif
     long position;               /*   of the list in the game file        */
#ifdef GCWINNT
     SHORT listing;
     SHORT listed;                /*   1 = the list has its heading        */
#else
     int listing;
     int listed;                  /*   1 = the list has its heading        */
#endif
     char list_user[UIDSIZ];      /*   whose games to list                 */
#ifdef GCWINNT
     SHORT flags;
#else
     int flags;
#endif
     char lines[4][LINELEN];      /*   talk at the bottom of a full screen */
     struct player player;
#ifdef GCWINNT
     SHORT rip;                   /*   1 = RIP graphics                    */
     SHORT entering;              /*   1 = enters a move with the mouse    */
#else
     int rip;                     /*   1 = RIP graphics                    */
     int entering;                /*   1 = enters a move with the mouse    */
#endif
     char squares[20];            /*   the squares of that move            */
};

struct clgame {                   /* a game, for the client                */
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     char white[CLUIDSIZ];
#ifdef GCWINNT
     SHORT white_castled[2];
     SHORT white_check;
#else
     int white_castled[2];
     int white_check;
#endif
     char black[CLUIDSIZ];
#ifdef GCWINNT
     SHORT black_castled[2];
     SHORT black_check;
#else
     int black_castled[2];
     int black_check;
#endif
     char begun[CLDATE];
     char last_date[CLDATE];
     char last_time[CLDATE];
#ifdef GCWINNT
     SHORT board[8][8];           /*   [row][column]                       */
     SHORT turn;
     SHORT moves;
#else
     int board[8][8];             /*   [row][column]                       */
     int turn;
     int moves;
#endif
     char last_move[CLLAST];
#ifdef GCWINNT
     SHORT unrated;
     SHORT draw;
     SHORT may_end;               /*   -1 = can be resigned                */
     SHORT over;                  /*   -1 = is over                        */
#else
     int unrated;
     int draw;
     int may_end;                 /*   -1 = can be resigned                */
     int over;                    /*   -1 = is over                        */
#endif
};

struct clline {                   /* a line of the list of games           */
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     char white[CLUIDSIZ];
     char black[CLUIDSIZ];
#ifdef GCWINNT
     SHORT moves;
#else
     int moves;
#endif
     char last_date[CLDATE];
     char begun[CLDATE];
#ifdef GCWINNT
     SHORT turn;
#else
     int turn;
#endif
};

struct clmoves {                  /* the moves of a game                   */
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     char white[CLMOVES][CLMOVE];
     char black[CLMOVES][CLMOVE];
#ifdef GCWINNT
     SHORT moves;
#else
     int moves;
#endif
};

struct clscore {                  /* a line of the high score list         */
     char userid[CLUIDSIZ];
     ULONG rating;
#ifdef GCWINNT
     SHORT wins;
     SHORT losses;
     SHORT draws;
     SHORT finished;
#else
     int wins;
     int losses;
     int draws;
     int finished;
#endif
};

#define sesof(usn) ((struct session *)ptrblok(sessions,usn))
#define ses sesof(usrnum)         /* data of the user                      */
#define oth sesof(othusn)         /* data of the other user                */

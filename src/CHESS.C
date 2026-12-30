#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   CHESS.C                                                               *
 *                                                                         *
 *   Tournament Chess II 5.00 for Worldgroup 3 (NT), by Tessier            *
 *   Technologies.                                                         *
 *                                                                         *
 *   Two users play each other, a move at a time; they need not be         *
 *   on-line together.  Terminals get lines, a full ANSI screen or RIP     *
 *   graphics; the second half, from client_data() on, serves the          *
 *   Windows client.                                                       *
 *                                                                         *
 *   Rebuilt from TTICHS.DLL: the names and comments are ours, those of    *
 *   the messages come from TTICHS.MSG.  "Original:" marks behaviour that  *
 *   looks like a mistake and is kept.  "No effect" marks an assignment    *
 *   whose value is never used: the registers of the original show that    *
 *   its source had one there, but not which value it was.                 *
 *                                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   CHESS.C                                                               *
 *                                                                         *
 *   Tournament Chess II 5.00 for Worldgroup 3 (DOS), by Tessier           *
 *   Technologies.                                                         *
 *                                                                         *
 *   Two users play each other, a move at a time; they need not be         *
 *   on-line together.  Terminals get lines, a full ANSI screen or RIP     *
 *   graphics; the second half, from client_data() on, serves the          *
 *   Windows client.                                                       *
 *                                                                         *
 *   Rebuilt from TTICHS.DLL: the names and comments are ours, those of    *
 *   the messages come from TTICHS.MSG.  "Original:" marks behaviour that  *
 *   looks like a mistake and is kept.                                     *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "gcsp.h"
#include "gcspsrv.h"
#include "ttichs.h"
#include "chess.h"

void chess_status(void);
GBOOL chess_logon(void);
void chess_finish(void);
void chess_hangup(void);
void chess_cleanup(void);
void chess_delete(char *userid);
GBOOL chess_input(void);
void agent_read(int direction,struct saunam *dpknam);
void agent_write(struct saunam *dpknam,USHORT length,void *value);
int global_command(void);
char *command_text(void);
#ifdef GCWINNT
void clear_pieces(SHORT side);
SHORT move_piece(int side);
#else
void clear_pieces(int side);
int move_piece(int side);
#endif
void show_info(void);
void update_info(void);
#ifdef GCWINNT
void create_game(SHORT number);
void draw_pieces(SHORT number,SHORT side);
void show_screen(SHORT number);
void send_white(SHORT number,int playing);
void send_black(SHORT number,int playing);
void send_both(SHORT number,int playing);
void send_waiting(SHORT number);
void tell_game(SHORT number,int except,int message,...);
void send_game(SHORT number,int except,char *text);
void send_others(SHORT number,char *text,int except,int except2);
#else
void create_game(int number);
void draw_pieces(int number,int side);
void show_screen(int number);
void send_white(int number,int playing);
void send_black(int number,int playing);
void send_both(int number,int playing);
void send_waiting(int number);
void tell_game(int number,int except,int message,...);
void send_game(int number,int except,char *text);
void send_others(int number,char *text,int except,int except2);
#endif
void tell_user(int message,...);
void show_text(char *text);
void tell_all(int message,...);
void save_player(char *userid);
#ifdef GCWINNT
ULONG average_rating(ULONG points,SHORT wins,SHORT losses,SHORT finished);
ULONG new_rating(long rating,long opponent,SHORT result);
void count_result(char *winner,char *loser,SHORT draw);
#else
ULONG average_rating(ULONG points,int wins,int losses,int finished);
ULONG new_rating(long rating,long opponent,int result);
void count_result(char *winner,char *loser,int draw);
#endif
void load_player(void);
#ifdef GCWINNT
int take_seat(char *userid,SHORT number);
#else
int take_seat(char *userid,int number);
#endif
void draw_white(int fromcol,int fromrow,int tocol,int torow,int piece);
void draw_black(int fromcol,int fromrow,int tocol,int torow,int piece);
void go_to(int col,int row);
#ifdef GCWINNT
void list_moves(SHORT number,SHORT first);
#else
void list_moves(int number,int first);
#endif
void scan_users(int full);
int start_game(void);
void show_high(int full);
#ifdef GCWINNT
void delete_moves(SHORT number,SHORT moves);
#else
void delete_moves(int number,int moves);
#endif
void drop_game(char *white,char *black);
ULONG rating_of(char *userid);
#ifdef GCWINNT
void draw_labels(SHORT side);
#else
void draw_labels(int side);
#endif
void list_present(void);
#ifdef GCWINNT
void list_watchers(SHORT number);
#else
void list_watchers(int number);
#endif
void show_board(void);
#ifdef GCWINNT
void draw_board(SHORT ansi,SHORT side);
#else
void draw_board(int ansi,int side);
#endif
void join_game(void);
void show_help(void);
void do_scan(void);
void do_high(void);
void flip_board(void);
void toggle_full(void);
void show_score(void);
#ifdef GCWINNT
void do_list(SHORT number);
#else
void do_list(int number);
#endif
void toggle_ansi(void);
void leave_module(void);
void try_move(void);
void do_talk(void);
void do_start(void);
void restore_screen(void);
void set_rated(void);
void show_games(void);
void do_yell(void);
#ifdef GCWINNT
int next_game(SHORT client);
void resign_game(SHORT number,SHORT client);
#else
int next_game(int client);
void resign_game(int number,int client);
#endif
void rip_move(int fromcol,int fromrow,int tocol,int torow,int piece);
void show_move(int fromcol,int fromrow,int tocol,int torow,int piece);
#ifdef GCWINNT
void send_board(SHORT ansi,SHORT number,int who);
#else
void send_board(int ansi,int number,int who);
#endif
void list_step(void);
void list_game(void);
void list_games(int which);
#ifdef GCWINNT
SHORT has_turn(void);
#else
int has_turn(void);
#endif
void end_listing(void);
#ifdef GCWINNT
void offer_draw(SHORT number,SHORT client);
SHORT is_move(void);
void tell_opponent(SHORT number,char *userid,char *text);
#else
void offer_draw(int number,int client);
int is_move(void);
void tell_opponent(int number,char *userid,char *text);
#endif
void show_others(void);
void sysop_menu(void);
void show_player(void);
#ifdef GCWINNT
SHORT pawn_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
SHORT rook_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
SHORT knight_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
SHORT bishop_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
SHORT queen_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
#else
int pawn_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
int rook_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
int knight_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
int bishop_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
int queen_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
#endif
int is_attacked(int side,int col,int row);
#ifdef GCWINNT
SHORT king_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
SHORT is_check(int fromcol,int fromrow,int tocol,int torow,int side,int castle,
             SHORT own);
SHORT no_moves(int side);
SHORT is_stuck(int side,int piece,int col,int row);
SHORT cannot_reach(int piece,int side,int fromcol,int fromrow,int tocol,
#else
int king_blocked(int side,int fromcol,int fromrow,int tocol,int torow);
int is_check(int fromcol,int fromrow,int tocol,int torow,int side,int castle,
             int own);
int no_moves(int side);
int is_stuck(int side,int piece,int col,int row);
int cannot_reach(int piece,int side,int fromcol,int fromrow,int tocol,
#endif
                 int torow);
#ifdef GCWINNT
SHORT king_away(int side,int fromcol,int fromrow,int tocol,int torow);
void show_valid(SHORT number,SHORT client);
SHORT show_piece_moves(int side,int piece,int col,int row,SHORT client);
SHORT is_blocked(int piece,int side,int fromcol,int fromrow,int tocol,int torow);
#else
int king_away(int side,int fromcol,int fromrow,int tocol,int torow);
void show_valid(int number,int client);
int show_piece_moves(int side,int piece,int col,int row,int client);
int is_blocked(int piece,int side,int fromcol,int fromrow,int tocol,int torow);
#endif
void show_piece(int col,int row,int piece);
#ifdef GCWINNT
SHORT is_activated(void);
#else
int is_activated(void);
#endif
char *rip_number(int value);
void enter_move(void);
void draw_square(int col,int row,int piece);
void mark_square(void);
void unmark_square(void);
void rip_list(void);
void do_rip_move(void);
void end_rip_move(void);
void client_data(char *name);
#ifdef GCWINNT
void convert_game(SHORT number);
SHORT read_game(SHORT number);
#else
void convert_game(int number);
int read_game(int number);
#endif
void client_list(char *name,int direction);
#ifdef GCWINNT
void send_clients(SHORT number,char *text,int except,int except2);
#else
void send_clients(int number,char *text,int except,int except2);
#endif
void client_valid(char *name);
void client_start(char *name);
void load_client(void);
void client_scores(char *name);
void convert_score(int i);
void client_last(char *name);
void client_users(char *name);
void client_all(void);
#ifdef GCWINNT
void update_clients(SHORT number);
#else
void update_clients(int number);
#endif
void announce_turn(void);
#ifdef GCWINNT
void client_join(SHORT number);
void send_input(SHORT number);
#else
void client_join(int number);
void send_input(int number);
#endif

struct module chess_module = {    /* module interface block                */
     "",                          /*   name, from TTICHS.MDF at start      */
     chess_logon,                 /*   user logon supplemental routine     */
     chess_input,                 /*   input routine if selected           */
     chess_status,                /*   status-input routine if selected    */
     NULL,                        /*   "injoth" routine for this module    */
     NULL,                        /*   user logoff supplemental routine    */
     chess_hangup,                /*   hangup (lost carrier) routine       */
     chess_cleanup,               /*   midnight cleanup routine            */
     chess_delete,                /*   delete-account routine              */
     chess_finish                 /*   finish-up (sys shutdown) routine    */
};

struct agent chess_agent = {      /* client/server agent                   */
     APPID,
     agent_read,
     agent_write,
     NULL,
     NULL
};

struct flddef player_fda[] = {    /* fields of a player in struct clgame   */
     {CVTFLD_CHAR,CLUIDSIZ,0,NULL},
#ifdef GCWINNT
     {CVTFLD_SHORT,2,30,NULL},
     {CVTFLD_SHORT,1,34,NULL},
#else
     {CVTFLD_SHORT,2,29,NULL},
     {CVTFLD_SHORT,1,33,NULL},
#endif
     FDAEND
};

struct flddef game_fda[] = {      /* fields of struct clgame               */
     {CVTFLD_SHORT,1,0,NULL},
     {CVTFLD_STRUCT,2,2,player_fda},
#ifdef GCWINNT
     {CVTFLD_CHAR,CLDATE,74,NULL},
     {CVTFLD_CHAR,CLDATE,82,NULL},
     {CVTFLD_CHAR,CLDATE,90,NULL},
     {CVTFLD_SHORT,64,98,NULL},
#else
     {CVTFLD_CHAR,CLDATE,72,NULL},
     {CVTFLD_CHAR,CLDATE,80,NULL},
     {CVTFLD_CHAR,CLDATE,88,NULL},
     {CVTFLD_SHORT,64,96,NULL},
     {CVTFLD_SHORT,1,224,NULL},
#endif
     {CVTFLD_SHORT,1,226,NULL},
#ifdef GCWINNT
     {CVTFLD_SHORT,1,228,NULL},
     {CVTFLD_CHAR,CLLAST,230,NULL},
     {CVTFLD_SHORT,1,238,NULL},
     {CVTFLD_SHORT,1,240,NULL},
     {CVTFLD_SHORT,1,242,NULL},
     {CVTFLD_SHORT,1,244,NULL},
#else
     {CVTFLD_CHAR,CLLAST,228,NULL},
     {CVTFLD_SHORT,1,235,NULL},
     {CVTFLD_SHORT,1,237,NULL},
     {CVTFLD_SHORT,1,239,NULL},
     {CVTFLD_SHORT,1,241,NULL},
#endif
     FDAEND
};

struct flddef line_fda[] = {      /* fields of struct clline               */
     {CVTFLD_SHORT,1,0,NULL},
     {CVTFLD_CHAR,2*CLUIDSIZ,2,NULL},
     {CVTFLD_SHORT,1,60,NULL},
     {CVTFLD_CHAR,CLDATE,62,NULL},
     {CVTFLD_CHAR,CLDATE,70,NULL},
     {CVTFLD_SHORT,1,78,NULL},
     FDAEND
};

struct flddef score_fda[] = {     /* fields of struct clscore              */
     {CVTFLD_CHAR,CLUIDSIZ,0,NULL},
#ifdef GCWINNT
     {CVTFLD_LONG,1,32,NULL},
     {CVTFLD_SHORT,1,36,NULL},
     {CVTFLD_SHORT,1,38,NULL},
     {CVTFLD_SHORT,1,40,NULL},
     {CVTFLD_SHORT,1,42,NULL},
#else
     {CVTFLD_LONG,1,29,NULL},
     {CVTFLD_SHORT,1,33,NULL},
     {CVTFLD_SHORT,1,35,NULL},
     {CVTFLD_SHORT,1,37,NULL},
     {CVTFLD_SHORT,1,39,NULL},
#endif
     FDAEND
};

struct flddef scores_fda[] = {    /* an array of them                      */
     {CVTFLD_STRUCT,HIGHROWS,0,score_fda},
     FDAEND
};

struct flddef moves_fda[] = {     /* fields of struct clmoves              */
     {CVTFLD_SHORT,1,0,NULL},
     {CVTFLD_CHAR,CLMOVES*CLMOVE,2,NULL},
     {CVTFLD_CHAR,CLMOVES*CLMOVE,1602,NULL},
     {CVTFLD_SHORT,1,3202,NULL},
     FDAEND
};

#ifdef GCWINNT
SHORT loaded=0;                   /* draw_board() has read these texts:    */
char *piece_text[19];             /*   CHSPC00.., the pieces               */
char *rated_text[2];              /*   rated, unrated                      */
char *line_text[8];               /*   CHSLN00.., lines next to the board  */
#else
int loaded=0;                     /* draw_board() has read these texts:    */
char *piece_text[19]={NULL};      /*   CHSPC00.., the pieces               */
char *rated_text[2]={NULL};       /*   rated, unrated                      */
char *line_text[8]={NULL};        /*   CHSLN00.., lines next to the board  */
#endif

char rip_digits[3];               /* text of rip_number()                  */
struct game game;                 /* record of the game file               */
struct move move;                 /* record of the move file               */
struct player player;             /* record of the player file             */
#ifndef GCWINNT
char spare;                       /* not used                              */
#endif
struct clgame *client_record;     /* a game as the client wants it         */
struct clline *client_line;       /* a line of its list of games           */
struct clscore client_high[HIGHROWS];/* its high score list                */
struct clmoves *client_moves;     /* the moves of a game                   */
char *option_text[4];             /* CHSBL00..: on, off, queen, knight     */
int chess_state;                  /* module number                         */
HMCVFILE messages;                /* TTICHS.MCV                            */
DFAFILE *game_file;               /* TTICHS2.DAT                           */
DFAFILE *move_file;               /* TTICMV2.DAT                           */
DFAFILE *player_file;             /* TTICPL2.DAT                           */
void *sessions;                   /* struct session of each user           */
int max_games;                    /* option MAXGAMES: games of a player    */
int max_days;                     /* option MAXDATE: days for a game       */
int max_idle;                     /* option MAXPLAY: days for a move       */
int min_moves;                    /* option MINMOVE: moves before RESIGN   */
int no_advert;                    /* no advertisement at logon             */
int no_turns;                     /* no list of waiting games at logon     */
int no_squares;                   /* draw_board() leaves RIP squares alone */
char command_char[2];             /* option GLOCHA: starts global commands */
char edited[UIDSIZ];              /* player that the Sysop edits, or "--"  */
char *activation;                 /* option ACTCOD                         */
char *chess_key;                  /* option CHSKEY                         */
char client_text[CLTEXT];         /* show_text() for a client program      */
#ifdef GCWINNT
SHORT *client_game;               /* game of each client program           */
#else
int *client_game;                 /* game of each client program           */
#endif

void EXPORT
init__ttichs(void)                /* start the module up                   */
{
     int number;

     stzcpy(chess_module.descrp,gmdnam("TTICHS.MDF"),MNMSIZ);
     chess_state=register_module(&chess_module);
     move_file=dfaOpen("TTICMV2.DAT",sizeof(struct move),NULL);
     game_file=dfaOpen("TTICHS2.DAT",sizeof(struct game),NULL);
     player_file=dfaOpen("TTICPL2.DAT",sizeof(struct player),NULL);
     messages=opnmsg("TTICHS.MCV");
     sessions=alcblok(nterms,sizeof(struct session));
     client_moves=alczer(sizeof(struct clmoves));
     client_line=alczer(sizeof(struct clline));
     client_record=alczer(sizeof(struct clgame));
     setmbk(messages);
     chess_key=stgopt(CHSKEY);
     max_games=numopt(MAXGAMES,1,999);
     max_idle=numopt(MAXPLAY,1,5000);
     max_days=numopt(MAXDATE,1,5000);
     min_moves=numopt(MINMOVE,0,200);
     activation=stgopt(ACTCOD);
     option_text[0]=stgopt(CHSBL00);
     option_text[1]=stgopt(CHSBL01);
     option_text[2]=stgopt(CHSBL02);
     option_text[3]=stgopt(CHSBL03);
     dfaSetBlk(game_file);
     number=0;
     if (dfaAcqEQ(&game,&number,0)) {
          no_advert=(game.turn ? 1 : 0);
          no_turns=(game.moves ? 1 : 0);
     }
     stzcpy(edited,"--",UIDSIZ);
     command_char[1]='\0';
     command_char[0]=chropt(GLOCHA);
     register_textvar("TTICHSC",command_text);
     globalcmd(global_command);
     register_agent(&chess_agent);
#ifdef GCWINNT
     client_game=alczer(nterms*sizeof(SHORT));
#else
     client_game=alczer(nterms*sizeof(int));
#endif
     hook_announce(announce_turn);
     if (is_activated()) {
          shocst("Tournament Chess v5.00/1.21 active.","");
     }
     else {
          shocst("Chess v5.00 not registered.","Tournament Chess v5.00.");
     }
}

void
chess_status(void)                /* status input: a long list goes on     */
{
     if (status == CYCLE) {
          if (ses->flags&LISTING) {
               list_step();
          }
     }
     else {
          dfsthn();
     }
}

GBOOL
chess_logon(void)                 /* a user logs on: tell about his games  */
{
     memset(ses,0,sizeof(struct session));
     setmbk(messages);
     dfaSetBlk(player_file);
     if (dfaAcqEQ(&ses->player,usaptr->userid,0)) {
          if (!no_turns && has_turn()) {
               stzcpy(ses->list_user,usaptr->userid,UIDSIZ);
               ses->listed=1;
               ses->listing=OWNGAMES;
               prfmlt(NEEDD);
               prfmlt(NEEDS1);
               outmlt(usrnum);
               stzcpy(ses->list_user,usaptr->userid,UIDSIZ);
               list_games(1);
               prfmlt(WHITEC);
          }
     }
     else if (!no_advert) {
          prfmlt(TRYCH);
     }
     return(0);
}

void
chess_finish(void)                /* the BBS shuts down                    */
{
     dfaClose(move_file);
     dfaClose(game_file);
     dfaClose(player_file);
     clsmsg(messages);
}

void
chess_hangup(void)                /* a user hung up                        */
{
     setmbk(messages);
     if (usrptr->state == chess_state) {
          tell_all(CHSBL57,usaptr->userid);
     }
}

void
chess_cleanup(void)               /* midnight: remove old games            */
{
     int days;

     dfaSetBlk(game_file);
     usrnum=-1;
     if (dfaQueryLO(0)) {
          do {
               dfaAbsRec(&game,0);
               if (game.status > 0) {
                    if (game.status == OVER) {
                         dfaDelete();
                         delete_moves(game.number,game.moves);
                         drop_game(game.white,game.black);
                         shocst("Tournament Chess","Chess #%hd - Reset ",
                                game.number);
                    }
                    else if (game.status == PLAYING) {
                         days=cofdat(today())-cofdat(dcdate(game.begun));
                         if (days > max_days) {
                              dfaDelete();
                              delete_moves(game.number,game.moves);
                              drop_game(game.white,game.black);
                              shocst("Tournament Chess",
                                     "Chess #%hd - Expired",game.number);
                         }
                         else {
                              days=cofdat(today())
                                   -cofdat(dcdate(game.last_date));
                              if (days > max_idle) {
                                   dfaDelete();
                                   delete_moves(game.number,game.moves);
                                   drop_game(game.white,game.black);
                                   shocst("Tournament Chess",
                                          "Chess #%hd - LM Expired",
                                          game.number);
                              }
                         }
                    }
               }
               dfaSetBlk(game_file);
          } while (dfaQueryNX());
     }
}

void
chess_delete(                     /* an account is deleted                 */
char *userid)
{
     dfaSetBlk(player_file);
     if (dfaAcqEQ(NULL,userid,0)) {
          dfaDelete();
     }
}

GBOOL
chess_input(void)                 /* input from a user of the module       */
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     char userid[UIDSIZ];

     setmbk(messages);
     if (ses->flags&LISTING) {
#ifdef GCWINNT
          btuclo(usrnum);
#else
          BTUCLO(usrnum);
#endif
          clrmlt();
          prfmlt(LISTABT);
          outmlt(usrnum);
          end_listing();
          return(1);
     }
     no_squares=1;
     switch (usrptr->substt) {
     case 0:
          if (!is_activated()) {
               prfmlt(usrptr->flags&MASTER ? SYSREG : NOTREG);
               outmlt(usrnum);
               return(0);
          }
          if (sameas(edited,usaptr->userid)) {
               prfmlt(BEINEDT);
               return(0);
          }
          load_player();
          stzcpy(ses->list_user,usaptr->userid,UIDSIZ);
          ses->lines[0][0]='\0';
          ses->lines[1][0]='\0';
          ses->lines[2][0]='\0';
          ses->lines[3][0]='\0';
          ses->flags=0;
          ses->listing=OWNGAMES;
          ses->listed=0;
          ses->game=0;
          ses->unused6=0;
          ses->unused2=0;
          tell_all(CHSBL56,usaptr->userid);
          ses->rip=0;
          ses->entering=0;
          if (samein("/RIP",languages[clingo]->name)) {
               ses->rip=1;
               ses->side=0;
               ses->player.scroll=1;
          }
          usrptr->substt=1;
          if (ses->rip) {
               prfmlt(RIPBOARD);
               list_present();
               prfmlt(WELCOME);
               usrptr->substt=LINEWHITE;
               outmlt(usrnum);
          }
          else {
               list_step();
          }
          clrmlt();
#ifdef GCWINNT
          btumil(usrnum,130);
#else
          BTUMIL(usrnum,130);
#endif
          ses->game=0;
          return(1);
     case SYSMENU:
          if (margc == 0) {
               prfmlt(ENTNOP);
#ifdef GCWINNT
               prfmlt(SYSOP1);
#endif
          }
          else if (sameas(margv[0],"x")) {
               usrptr->substt=LINEWHITE;
               ses->game=0;
               if (!ses->rip) {
#ifdef GCWINNT
                    btupmt(usrnum,':');
#else
                    BTUPMT(usrnum,':');
#endif
               }
               list_present();
               break;
          }
          else if (sameas(margv[0],"1")) {
               prfmlt(SYSOPA1A);
               usrptr->substt=SYSUSER;
               break;
          }
          else if (sameas(margv[0],"2")) {
               prfmlt(COMSOON);
#ifdef GCWINNT
               prfmlt(SYSOP1);
#endif
          }
          else if (sameas(margv[0],"3")) {
               prfmlt(COMSOON);
#ifdef GCWINNT
               prfmlt(SYSOP1);
#endif
          }
          else if (sameas(margv[0],"4")) {
               prfmlt(RESETG);
               usrptr->substt=SYSRESET;
               break;
          }
          else if (sameas(margv[0],"5")) {
               prfmlt(SYSOP5A,option_text[no_advert],option_text[no_turns]);
               usrptr->substt=SYSLOGON;
               break;
          }
#ifdef GCWINNT
          else {
               prfmlt(SYSOP1);
          }
#else
          prfmlt(SYSOP1);
#endif
          break;
     case SYSRESET:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(INVENT);
               prfmlt(RESETG);
               break;
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    prfmlt(SYSOP1);
                    usrptr->substt=SYSMENU;
                    break;
               }
               if (atoi(margv[0]) > 0) {
                    dfaSetBlk(game_file);
                    number=atol(margv[0]);
                    if (dfaAcqEQ(&game,&number,0)) {
                         game.status=OVER;
                         dfaUpdate(&game);
                         prfmlt(GAMRST1,number);
                         prfmlt(SYSOP1);
                         break;
                    }
               }
          }
          prfmlt(INVENT);
          prfmlt(RESETG);
          break;
     case SYSLOGON:
          if (margc == 0) {
               prfmlt(ENTNOP);
               prfmlt(SYSOP5A,option_text[no_advert],option_text[no_turns]);
               break;
          }
          if (sameas(margv[0],"x")) {
               prfmlt(SYSOP1);
               usrptr->substt=SYSMENU;
               break;
          }
          if (sameas(margv[0],"1")) {
               no_advert=(no_advert ? 0 : 1);
          }
          else if (sameas(margv[0],"2")) {
               no_turns=(no_turns ? 0 : 1);
          }
          dfaSetBlk(game_file);
          number=0;
          if (dfaAcqEQ(&game,&number,0)) {
               game.turn=no_advert;
               game.moves=no_turns;
               dfaUpdate(&game);
          }
          prfmlt(SYSOP5A,option_text[no_advert],option_text[no_turns]);
          break;
     case SYSUSER:
          if (margc == 0) {
               prfmlt(ENTNOP);
#ifdef GCWINNT
               prfmlt(SYSOPA1A);
#endif
          }
          else {
               rstrin();
               stzcpy(userid,margv[0],UIDSIZ);
               if (instat(userid,chess_state)) {
                    prfmlt(CANOTED);
                    prfmlt(SYSOP1);
                    usrptr->substt=SYSMENU;
                    break;
               }
               stzcpy(edited,userid,UIDSIZ);
               dfaSetBlk(player_file);
               if (dfaAcqEQ(&ses->player,userid,0)) {
                    strcpy(ses->player.userid,edited);
                    show_player();
#ifdef GCWINNT
                    btumil(usrnum,1);
#else
                    BTUMIL(usrnum,1);
#endif
                    usrptr->substt=SYSEDIT;
                    break;
               }
               if (sameas(margv[0],"x")) {
                    prfmlt(SYSOP1);
                    usrptr->substt=SYSMENU;
                    break;
               }
               prfmlt(INVUSER);
#ifdef GCWINNT
               prfmlt(SYSOPA1A);
#endif
          }
#ifndef GCWINNT
          prfmlt(SYSOPA1A);
#endif
          break;
     case SYSEDIT:
          if (margc == 0) {
               prfmlt(ENTNOP);
#ifdef GCWINNT
               show_player();
#endif
          }
          else {
               if (sameas(margv[0],"0")) {
                    ses->player.scroll=!ses->player.scroll;
               }
               if (sameas(margv[0],"1")) {
                    prfmlt(SYSOPA3);
                    usrptr->substt=SYSRATING;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"2")) {
                    prfmlt(SYSOPA4);
                    usrptr->substt=SYSWINS;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"3")) {
                    prfmlt(SYSOPA5);
                    usrptr->substt=SYSLOSSES;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"4")) {
                    prfmlt(SYSOPA6);
                    usrptr->substt=SYSDRAWS;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"5")) {
                    prfmlt(SYSOPA7);
                    usrptr->substt=SYSFINISHED;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"6")) {
                    prfmlt(SYSOPA8);
                    usrptr->substt=SYSGAMES;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"7")) {
                    prfmlt(SYSOPA9);
                    usrptr->substt=SYSLOWEST;
#ifdef GCWINNT
                    btumil(usrnum,20);
#else
                    BTUMIL(usrnum,20);
#endif
                    break;
               }
               if (sameas(margv[0],"8")) {
                    ses->player.announce=!ses->player.announce;
               }
               if (sameas(margv[0],"9")) {
                    ses->player.ansi=!ses->player.ansi;
               }
               if (sameas(margv[0],"X")) {
                    stzcpy(edited,"--",UIDSIZ);
#ifdef GCWINNT
                    btumil(usrnum,80);
#else
                    BTUMIL(usrnum,80);
#endif
                    load_player();
                    prfmlt(SYSOP1);
                    usrptr->substt=SYSMENU;
                    break;
               }
#ifdef GCWINNT
               btumil(usrnum,1);
               show_player();
#else
               BTUMIL(usrnum,1);
#endif
          }
#ifndef GCWINNT
          show_player();
#endif
          break;
     case SYSRATING:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA3);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atol(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.rating=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA3);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA3);
          }
#endif
          break;
     case SYSWINS:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA4);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atoi(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.wins=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA4);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA4);
          }
#endif
          break;
     case SYSLOSSES:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA5);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atoi(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.losses=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA5);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA5);
          }
#endif
          break;
     case SYSDRAWS:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA6);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atoi(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.draws=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA6);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA6);
          }
#endif
          break;
     case SYSFINISHED:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA7);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atoi(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.finished=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA7);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA7);
          }
#endif
          break;
     case SYSGAMES:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA8);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atoi(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.games=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA8);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA8);
          }
#endif
          break;
     case SYSLOWEST:
#ifdef GCWINNT
          if (margc == 0) {
               prfmlt(SYSOPA9);
          }
          else {
#else
          if (margc) {
#endif
               if (sameas(margv[0],"x")) {
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else if (atol(margv[0]) > 0 || sameas(margv[0],"0")) {
                    ses->player.lowest=atol(margv[0]);
                    show_player();
                    usrptr->substt=SYSEDIT;
               }
               else {
                    prfmlt(INVENT);
                    prfmlt(SYSOPA9);
               }
          }
#ifndef GCWINNT
          else {
               prfmlt(SYSOPA9);
          }
#endif
          break;
     default:
          if (ses->flags == LISTING) {
#ifdef GCWINNT
               btuclo(usrnum);
#else
               BTUCLO(usrnum);
#endif
               clrmlt();
               prfmlt(LISTABT);
               outmlt(usrnum);
               end_listing();
               return(1);
          }
          if (ses->entering) {
               if (margc == 2 && sameas(margv[0],"RIPMOVE")) {
                    if (strlen(margv[1]) > 2) {
                         strcat(ses->squares," ");
                         strcat(ses->squares,margv[1]);
                         do_rip_move();
                    }
                    else if (strlen(ses->squares) == 0) {
                         strcpy(ses->squares,margv[1]);
                         mark_square();
                    }
                    else {
                         unmark_square();
                         strcat(ses->squares," ");
                         strcat(ses->squares,margv[1]);
                         prfmlt(DONMOV);
                         outmlt(usrnum);
                         clrmlt();
                         end_rip_move();
                    }
               }
               else {
                    do_talk();
               }
               break;
          }
          if (margc == 1 && sameas(margv[0],"RIPLIST")) {
               rip_list();
               break;
          }
          if ((usrptr->substt > WAITWHITE && usrptr->substt < WAITBLACK)
           || (usrptr->substt > WAITBLACK && usrptr->substt < WAITEND)) {
               restore_screen();
               break;
          }
          if (margc == 0) {
#ifdef GCWINNT
               if (ses->game == 0) {
                    list_present();
#else
               if (ses->game) {
                    list_watchers(ses->game);
#endif
               }
               else {
#ifdef GCWINNT
                    list_watchers(ses->game);
#else
                    list_present();
#endif
               }
          }
          else if (sameas(margv[0],"menu") && sameas(usaptr->userid,"Sysop")) {
               sysop_menu();
          }
          else if (sameas(margv[0],"board") && ses->game > 0) {
               no_squares=0;
               show_board();
          }
          else if (atoi(margv[0]) > 0 && margc == 1) {
               no_squares=0;
               dfaSetBlk(game_file);
               number=atol(margv[0]);
               if (!dfaAcqEQ(&game,&number,0)) {
                    prfmlt(NOTOPN);
                    break;
               }
               ses->lines[0][0]='\0';
               ses->lines[1][0]='\0';
               ses->lines[2][0]='\0';
               ses->lines[3][0]='\0';
               tell_game(ses->game,usrnum,CHSBL43,usaptr->userid,
                         (int)atol(margv[0]));
               usrptr->substt-=ses->game;
               ses->game=atol(margv[0]);
               tell_game(ses->game,usrnum,CHSBL44,usaptr->userid);
               usrptr->substt+=ses->game;
               ses->side=0;
               if (!ses->player.scroll) {
                    usrptr->substt=ses->game+FULLWHITE;
               }
               if (sameas(game.black,usaptr->userid) && !ses->rip) {
                    ses->side=1;
                    if (usrptr->substt > FULLWHITE) {
                         usrptr->substt+=1000;
                    }
                    else if (usrptr->substt > LINEWHITE) {
                         usrptr->substt-=1000;
                    }
               }
               show_board();
               list_watchers(ses->game);
          }
          else if (ses->rip && sameas(margv[0],"MOVE") && !ses->entering) {
               enter_move();
          }
          else if (sameas(margv[0],"yell")) {
               do_yell();
          }
          else if (sameas(margv[0],"rate") && ses->game > 0) {
               set_rated();
          }
          else if (sameas(margv[0],"next")) {
               no_squares=0;
               next_game(0);
          }
          else if (sameas(margv[0],"start")) {
               no_squares=0;
               do_start();
          }
          else if (sameas(margv[0],"join") && ses->game > 0) {
               join_game();
          }
          else if (sameas(margv[0],"x")) {
               leave_module();
               return(0);
          }
          else if (sameas(margv[0],"?")) {
               show_help();
          }
          else if (sameas(margv[0],"scan")) {
               do_scan();
               return(1);
          }
          else if (sameas(margv[0],"ansi") && usrptr->substt < FULLWHITE) {
               toggle_ansi();
          }
          else if (sameas(margv[0],"score")) {
               show_score();
          }
          else if (sameas(margv[0],"draw") && ses->game > 0) {
               offer_draw(ses->game,0);
          }
          else if (sameas(margv[0],"show") && usrptr->substt < FULLWHITE) {
               show_games();
          }
          else if (sameas(margv[0],"flip")) {
               flip_board();
          }
          else if (sameas(margv[0],"high")) {
               do_high();
               return(1);
          }
          else if (sameas(margv[0],"full")) {
               toggle_full();
          }
          else if (sameas(margv[0],"valid") && usrptr->substt <= FULLWHITE) {
               show_valid(ses->game,0);
          }
          else if (sameas(margv[0],"resign") && ses->game > 0) {
               resign_game(ses->game,0);
          }
          else if (sameas(margv[0],"list") && ses->game > 0) {
               do_list(ses->game);
          }
          else if (is_move() && ses->game > 0) {
               try_move();
          }
          else {
               do_talk();
          }
          if (usrptr->substt > FULLWHITE && usrptr->substt < SYSMENU) {
               go_to(0,20);
               prfmlt(BLACKBD);
               go_to(1,20);
               prfmlt(TALK);
               go_to(3,20);
          }
     }
     outmlt(usrnum);
     clrmlt();
     return(1);
}

void
agent_read(                       /* the client program reads a dynapak    */
int direction,                    /*   0 = this one, 1 = the next one      */
struct saunam *dpknam)
{
     char *name;

#ifdef GCWINNT
     if (!is_activated() && !stdchk("")) {
          rejectreq();
          return;
     }
     name=cnvs2d(dpknam);
     setmbk(messages);
     if (samepato("sa:gamlst",name)) {
          *namtmp=*dpknam;
          client_list(name,direction);
          return;
     }
     if (direction) {
          rejectreq();
          return;
     }
     if (samepato("sa:hihsco",name)) {
          client_scores(name);
          return;
     }
     if (samepato("sa:minmov",name)) {
          sprintf(rsptmp,"%d",min_moves);
          rsp2read(NULL,-1,rsptmp,NULL);
          return;
     }
     if (samepat("sau:next",name)) {
          next_game(1);
          return;
     }
     if (samepato("sa:lstmov",name)) {
          client_last(name);
          return;
     }
     if (samepato("sa:gamdat",name)) {
          client_data(name);
          return;
     }
     if (samepat("sau:exgame",name)) {
          tell_game(client_game[usrnum],usrnum,CHSBL55,
                    usaptr->userid);
          memset(&client_game[usrnum],0,sizeof(SHORT));
          rejectreq();
          return;
     }
     if (samepato("sa:validm",name)) {
          client_valid(name);
          return;
     }
     if (samepato("sa:lstusr",name)) {
          client_users(name);
          return;
     }
     if (samepat("sa:lstall",name)) {
          client_all();
          return;
     }
     if (samepato("sau:stagam",name)) {
          client_start(name);
          return;
#else
     if (is_activated() || stdchk("")) {
          name=cnvs2d(dpknam);
          setmbk(messages);
          if (samepato("sa:gamlst",name)) {
               *namtmp=*dpknam;
               client_list(name,direction);
               return;
          }
          if (direction == 0) {
               if (samepato("sa:hihsco",name)) {
                    client_scores(name);
                    return;
               }
               if (samepato("sa:minmov",name)) {
                    sprintf(rsptmp,"%d",min_moves);
                    rsp2read(NULL,-1,rsptmp,NULL);
                    return;
               }
               if (samepat("sau:next",name)) {
                    next_game(1);
                    return;
               }
               if (samepato("sa:lstmov",name)) {
                    client_last(name);
                    return;
               }
               if (samepato("sa:gamdat",name)) {
                    client_data(name);
                    return;
               }
               if (samepat("sau:exgame",name)) {
                    tell_game(client_game[usrnum],usrnum,CHSBL55,
                              usaptr->userid);
                    memset(&client_game[usrnum],0,sizeof(int));
                    rejectreq();
                    return;
               }
               if (samepato("sa:validm",name)) {
                    client_valid(name);
                    return;
               }
               if (samepato("sa:lstusr",name)) {
                    client_users(name);
                    return;
               }
               if (samepat("sa:lstall",name)) {
                    client_all();
                    return;
               }
               if (samepato("sau:stagam",name)) {
                    client_start(name);
                    return;
               }
          }
#endif
     }
     rejectreq();
}

void
agent_write(                      /* the client program writes a dynapak   */
struct saunam *dpknam,
USHORT length,
void *value)
{
     char *name;
     char *text;
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     int i;
#ifdef GCWINNT
     int unrated;
     SHORT wanted;
#endif

#ifdef GCWINNT
     text=NULL;                   /* No effect                             */
#endif
     text=value;
#ifdef GCWINNT
     if (!is_activated() || !stdchk("")) {
          rejectreq();
          return;
     }
     if (length == 0) {
          rejectreq();
          return;
     }
     setmbk(messages);
     name=cnvs2d(dpknam);
     if (sameas("sau:moveme",name) && length > 0) {
          if (itemcnt(text) != 3 && itemcnt(text) != 4) {
#else
     if (is_activated() && stdchk("") && length) {
          setmbk(messages);
          name=cnvs2d(dpknam);
          if (sameas("sau:moveme",name) && length > 0) {
               if (itemcnt(text) != 3 && itemcnt(text) != 4) {
                    rejectreq();
                    return;
               }
               number=atol(itemidx(text,0));
               if (!read_game(number)) {
                    rejectreq();
                    return;
               }
               input[0]='\0';
               for (i=1 ; itemcnt(text) > i ; i++) {
                    if (i != 1) {
                         strcat(input," ");
                    }
                    strcat(input,itemidx(text,i));
               }
               inplen=strlen(input);
               parsin();
               if (!is_move()) {
                    rejectreq();
                    return;
               }
               load_client();
               setmbk(messages);
               switch (game.status) {
               case WANTBLACK:
               case PLAYING:
               case WANTWHITE:
                    if (sameas(usaptr->userid,game.white)) {
                         if (game.turn == 0) {
                              move_piece(0);
                              sprintf(rsptmp,"%s",client_text);
                         }
                         else {
                              sprintf(rsptmp,"%s",rawmsg(CHSBL65));
                         }
                    }
                    else if (sameas(usaptr->userid,game.black)) {
                         if (game.turn == 1) {
                              move_piece(1);
                              sprintf(rsptmp,"%s",client_text);
                         }
                         else {
                              sprintf(rsptmp,"%s",rawmsg(CHSBL65));
                         }
                    }
                    else {
                         sprintf(rsptmp,"%s",rawmsg(CHSBL66));
                    }
                    break;
               }
               stp4cs(rsptmp);
               rsp2write(0,-1,rsptmp,NULL);
               return;
          }
          if (sameas("sau:yell",name) && length < 100) {
               if (!client_game[usrnum]) {
                    rejectreq();
                    return;
               }
               tell_all(CHSBL59,usaptr->userid,text);
               clrmlt();
#endif
               rejectreq();
               return;
          }
#ifdef GCWINNT
          number=atol(itemidx(text,0));
          if (!read_game(number)) {
#else
          if (sameas("sau:offdra",name)) {
               offer_draw(atol(value),1);
               return;
          }
          if (sameas("sau:tlkout",name)) {
               if (itemcnt(text) != 2) {
                    rejectreq();
                    return;
               }
               number=atol(itemidx(text,0));
               if (!read_game(number) || strlen(itemidx(text,1)) > 100) {
                    rejectreq();
                    return;
               }
               tell_game(number,usrnum,CHSBL46,usaptr->userid,
                         itemidx(text,1));
#endif
               rejectreq();
               return;
          }
#ifdef GCWINNT
          input[0]='\0';
          for (i=1 ; itemcnt(text) > i ; i++) {
               if (i != 1) {
                    strcat(input," ");
               }
               strcat(input,itemidx(text,i));
          }
          inplen=strlen(input);
          parsin();
          if (!is_move()) {
               rejectreq();
#else
          if (sameas("sau:resign",name)) {
               resign_game(atol(value),1);
#endif
               return;
          }
#ifdef GCWINNT
          load_client();
          setmbk(messages);
          switch (game.status) {
          case WANTBLACK:
          case PLAYING:
          case WANTWHITE:
               if (sameas(usaptr->userid,game.white)) {
                    if (game.turn == 0) {
                         move_piece(0);
                         sprintf(rsptmp,"%s",client_text);
                    }
                    else {
                         sprintf(rsptmp,"%s",rawmsg(CHSBL65));
                    }
               }
               else if (sameas(usaptr->userid,game.black)) {
                    if (game.turn == 1) {
                         move_piece(1);
                         sprintf(rsptmp,"%s",client_text);
                    }
                    else {
                         sprintf(rsptmp,"%s",rawmsg(CHSBL65));
                    }
               }
               else {
                    sprintf(rsptmp,"%s",rawmsg(CHSBL66));
               }
               break;
          }
          stp4cs(rsptmp);
          rsp2write(0,-1,rsptmp,NULL);
          return;
     }
     if (sameas("sau:yell",name) && length < 100) {
          if (client_game[usrnum]) {
               tell_all(CHSBL59,usaptr->userid,text);
               clrmlt();
          }
          rejectreq();
          return;
     }
     if (sameas("sau:offdra",name)) {
          offer_draw(atol(value),1);
          return;
     }
     if (sameas("sau:tlkout",name)) {
          if (itemcnt(text) != 2) {
               rejectreq();
#else
          if (sameas("sau:joigam",name)) {
               client_join(atol(value));
#endif
               return;
          }
#ifdef GCWINNT
          number=atol(itemidx(text,0));
          if (!read_game(number) || strlen(itemidx(text,1)) > 100) {
               rejectreq();
               return;
          }
          tell_game(number,usrnum,CHSBL46,usaptr->userid,
                    itemidx(text,1));
          rejectreq();
          return;
     }
     if (sameas("sau:resign",name)) {
          resign_game(atol(value),1);
          return;
     }
     if (sameas("sau:joigam",name)) {
          client_join(atol(value));
          return;
     }
     if (sameas("sau:rating",name)) {
          if (itemcnt(text) != 2 || !read_game(atol(itemidx(text,0)))) {
               rejectreq();
               return;
          }
          if (!sameas(itemidx(text,1),"ON")
           && !sameas(itemidx(text,1),"OFF")) {
               rejectreq();
               return;
          }
          unrated=(sameas(itemidx(text,1),"ON") ? 0 : 1);
          if (game.moves == 0 && (sameas(usaptr->userid,game.white)
            || sameas(usaptr->userid,game.black))) {
               game.unrated=unrated;
#else
          if (sameas("sau:rating",name)) {
               if (itemcnt(text) != 2 || !read_game(atol(itemidx(text,0)))
                || (!sameas(itemidx(text,1),"ON")
                 && !sameas(itemidx(text,1),"OFF"))) {
                    rejectreq();
                    return;
               }
               number=(sameas(itemidx(text,1),"ON") ? 0 : 1);
               if (game.moves || (!sameas(usaptr->userid,game.white)
                 && !sameas(usaptr->userid,game.black))) {
                    rejectreq();
                    return;
               }
               game.unrated=number;
#endif
               dfaUpdate(&game);
#ifdef GCWINNT
               strcpy(rsptmp,unrated == 0 ? "ON" : "OFF");
#else
               strcpy(rsptmp,number == 0 ? "ON" : "OFF");
#endif
               rsp2read(NULL,-1,rsptmp,NULL);
               return;
          }
#ifdef GCWINNT
          rejectreq();
          return;
     }
     if (sameas("sau:ingame",name)) {
          wanted=atol(value);
          if (client_game[usrnum] != wanted && read_game(wanted)) {
               if (client_game[usrnum]) {
                    tell_game(client_game[usrnum],usrnum,CHSBL43,
                              usaptr->userid,wanted);
#else
          if (sameas("sau:ingame",name)) {
               number=atol(value);
               if (client_game[usrnum] != number && read_game(number)) {
                    if (client_game[usrnum]) {
                         tell_game(client_game[usrnum],usrnum,CHSBL43,
                                   usaptr->userid,number);
                    }
                    client_game[usrnum]=number;
                    tell_game(number,usrnum,CHSBL44,usaptr->userid);
#endif
               }
#ifdef GCWINNT
               client_game[usrnum]=wanted;
               tell_game(wanted,usrnum,CHSBL44,usaptr->userid);
#endif
          }
#ifdef GCWINNT
          rejectreq();
          return;
#endif
     }
     rejectreq();
}

int
global_command(void)              /* chess commands from anywhere          */
{
     int number;
#ifdef GCWINNT
     SHORT ansi;
#else
     int ansi;
#endif
     int language;
     char *command;
     struct player record;

     setmbk(messages);
#ifdef GCWINNT
     if (usrptr->state == chess_state || !is_activated() || !haskey(chess_key)
      || margc == 0) {
          return(0);
     }
     else {
#else
     if (usrptr->state != chess_state && is_activated() && haskey(chess_key)
      && margc) {
#endif
          if (is_move() && usrptr->state != chess_state) {
               load_player();
               dfaSetBlk(game_file);
               if (!ses->player.game) {
                    prfmlt(MUSPLAY1);
                    outmlt(usrnum);
                    return(1);
               }
               dfaSetBlk(game_file);
               if (dfaAcqEQ(&game,&ses->player.game,0)) {
                    switch (game.status) {
                    case PLAYING:
                         if (sameas(usaptr->userid,game.white)) {
                              if (game.turn == 0) {
                                   move_piece(0);
                              }
                              else {
                                   prfmlt(NOTTURN);
                              }
                         }
                         else if (sameas(usaptr->userid,game.black)) {
                              if (game.turn == 1) {
                                   move_piece(1);
                              }
                              else {
                                   prfmlt(NOTTURN);
                              }
                         }
                         break;
                    case OVER:
                         prfmlt(GOVER);
                         break;
                    default:
                         prfmlt(STARTED);
                         break;
                    }
               }
               else {
                    prfmlt(STARTED);
               }
               outmlt(usrnum);
               return(1);
          }
#ifdef GCWINNT
          if (margv[0][0] != command_char[0]) {
               return(0);
          }
          else {
#else
          if (margv[0][0] == command_char[0]) {
#endif
               ansi=(usaptr->ansifl&ANSON ? 1 : 0);
               language=clingo;
               clingo=0;
               command=margv[0]+1;
               if (sameas(command,"join")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(TYPHELP1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (ses->player.games >= max_games) {
                         prfmlt(PLAYMAX1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (take_seat(usaptr->userid,ses->player.game) == 1) {
                         draw_board(ansi,0);
                         load_player();
                         ses->player.games++;
                         save_player(usaptr->userid);
                    }
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"show") && margc < 3) {
                    rstrin();
                    load_player();
                    dfaSetBlk(game_file);
                    ses->listed=0;
                    ses->listing=USERGAMES;
                    stzcpy(ses->list_user,
                           margc == 1 ? usaptr->userid : margv[1],UIDSIZ);
                    if (margc == 1) {
                         ses->listing=OWNGAMES;
                         list_games(0);
                         pmlt("\n\33[37m");
                         outmlt(usrnum);
                         return(1);
                    }             /* Original: no list for "show user"     */
               }
               if (sameas(command,"turn")) {
                    load_player();
                    dfaSetBlk(game_file);
                    stzcpy(ses->list_user,usaptr->userid,UIDSIZ);
                    ses->listing=OWNGAMES;
                    ses->listed=1;
                    prfmlt(NEEDD);
                    prfmlt(NEEDS1);
                    outmlt(usrnum);
                    list_games(1);
                    pmlt("\n\33[37m");
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"play")) {
                    load_player();
                    dfaSetBlk(game_file);
                    ses->listed=1;
                    prfmlt(NEEDE);
                    prfmlt(NEEDS1);
                    outmlt(usrnum);
                    list_games(2);
                    pmlt("\n\33[37m");
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"high")) {
                    load_player();
                    dfaSetBlk(game_file);
                    show_high(0);
                    pmlt("\n\33[37m");
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"start")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (ses->player.games >= max_games) {
                         prfmlt(PLAYMAX1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (start_game() == 1) {
                         prfmlt(START1,game.number);
                         draw_board(ansi,0);
                    }
                    else {
                         prfmlt(NSTART);
                    }
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"next")) {
                    load_player();
                    dfaSetBlk(game_file);
                    ses->game=ses->player.game;
                    number=next_game(0);
                    if (number) {
                         dfaSetBlk(player_file);
                         if (dfaAcqEQ(&record,usaptr->userid,0)) {
                              record.game=number;
                              dfaUpdate(&record);
                         }
                         draw_board(ansi,!sameas(usaptr->userid,game.white));
                    }
                    else {
                         prfmlt(NOTYTRN1);
                    }
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"score")) {
                    load_player();
                    dfaSetBlk(game_file);
                    show_score();
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"announce")) {
                    load_player();
                    dfaSetBlk(game_file);
                    dfaSetBlk(player_file);
                    if (dfaAcqEQ(&record,usaptr->userid,0)) {
                         record.announce=!record.announce;
                         prfmlt(record.announce ? GLO2A : GLO1A);
                         dfaUpdate(&record);
                         outmlt(usrnum);
                         return(1);
                    }
               }
               if (sameas(command,"game") && margc == 2) {
                    load_player();
                    dfaSetBlk(game_file);
                    dfaSetBlk(player_file);
                    if (dfaAcqEQ(&record,usaptr->userid,0)) {
                         record.game=atol(margv[1]);
                         prfmlt(NOWGAME1,record.game);
                         dfaUpdate(&record);
                         outmlt(usrnum);
                         return(1);
                    }
               }
               if (sameas(command,"chess")) {
                    load_player();
                    dfaSetBlk(game_file);
                    prfmlt(ansi ? GLOCHESC : GLOCHESB,ses->player.game);
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"valid")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(MUSVAL1);
                         outmlt(usrnum);
                         return(1);
                    }
                    show_valid(ses->player.game,0);
                    outmlt(usrnum);
                    return(1);
               }
               if (sameas(command,"board")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(MUSVIEW1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (dfaAcqEQ(&game,&ses->player.game,0)) {
                         draw_board(ansi,sameas(game.black,usaptr->userid));
                         outmlt(usrnum);
                         return(1);
                    }
               }
               if (sameas(command,"resign")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(MUSRES1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (dfaAcqEQ(&game,&ses->player.game,0)) {
                         resign_game(ses->player.game,0);
                         outmlt(usrnum);
                         return(1);
                    }
               }
               if (sameas(command,"draw")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(MUSDRAW1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (dfaAcqEQ(&game,&ses->player.game,0)) {
                         offer_draw(ses->player.game,0);
                         outmlt(usrnum);
                         return(1);
                    }
               }
               if (sameas(command,"list") && margc == 2) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(MUSLST1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (dfaAcqEQ(&game,&ses->player.game,0)) {
                         do_list(ses->player.game);
                         pmlt("\n\33[37m");
                         outmlt(usrnum);
                         return(1);
                    }
               }
               if (sameas(command,"flip")) {
                    load_player();
                    dfaSetBlk(game_file);
                    if (!ses->player.game) {
                         prfmlt(MUSVIEW1);
                         outmlt(usrnum);
                         return(1);
                    }
                    if (dfaAcqEQ(&game,&ses->player.game,0)) {
                         draw_board(ansi,!sameas(game.black,usaptr->userid));
                         outmlt(usrnum);
                         return(1);
                    }
               }
               clingo=language;
          }
     }
     return(0);
}

char *
command_text(void)                /* text variable TTICHSC                 */
{
     return(command_char);
}

void
clear_pieces(                     /* wipe the pieces off a full screen     */
#ifdef GCWINNT
SHORT side)
#else
int side)
#endif
{
     int col;
     int row;

     setmbk(messages);
     for (col=0 ; col < 8 ; col++) {
          for (row=0 ; row < 8 ; row++) {
               go_to(col*5+3,row*2+3);
               if (game.board[col][row]) {
                    prfmlt((col%2 == 0 && row%2 == 0) || (col%2 && row%2)
                           ? WHITE : BLACK);
                    go_to((side ? 7-col : col)*5+3,(side ? 7-row : row)*2+4);
                    prfmlt((col%2 == 0 && row%2 == 0) || (col%2 && row%2)
                           ? WHITE : BLACK);
               }
               outmlt(usrnum);
          }
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
move_piece(                       /* the move in margv[]                   */
int side)
{
     int fromcol;
     int fromrow;
     int tocol;
     int torow;
#ifdef GCWINNT
     SHORT mate;
#else
     int mate;
#endif
     int castle;
     char letter;
     char action;
     char toletter;
     char fromletter;
#ifdef GCWINNT
     SHORT check;
#else
     int check;
#endif
     char *text;
     char *tomate;
#ifndef GCWINNT
     int width;
#endif
     char key[12];

     fromcol=tolower(margv[0][0])-'a';
     fromrow=abs(margv[0][1]-'8');
     tocol=tolower(margv[1][0])-'a';
     torow=abs(margv[1][1]-'8');
     toletter=tocol+'A';
     fromletter=fromcol+'A';
     castle=0;
     if (((side == 0 && game.board[fromcol][fromrow] == WPAWN && torow == 0)
       || (side && game.board[fromcol][fromrow] == BPAWN && torow == 7))
      && (margc != 3 || (!sameto(margv[2],option_text[2])
        && !sameto(margv[2],option_text[3])))) {
          tell_user(CHSBL04,option_text[3],option_text[2]);
          return(0);
     }
     if (is_check(fromcol,fromrow,tocol,torow,side,castle,1)) {
          tell_user(CHSBL05);
          return(0);
     }
     if (fromcol < 0 || fromcol > 7 || fromrow < 0 || fromrow > 7
#ifdef GCWINNT
      || tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          tell_user(CHSBL06);
          return(0);
     }
     if ((side == 0 && game.board[fromcol][fromrow] > 10)
#else
      || tocol < 0 || tocol > 7 || torow < 0 || torow > 7
      || (side == 0 && game.board[fromcol][fromrow] > 10)
#endif
      || (side && game.board[fromcol][fromrow] < 10)) {
          tell_user(CHSBL06);
          return(0);
     }
     switch (game.board[fromcol][fromrow]) {
     case WPAWN:
     case BPAWN:
          letter='P';
          if (pawn_blocked(side,fromcol,fromrow,tocol,torow)) {
               tell_user(CHSBL06);
               return(0);
          }
          if (abs(fromrow-torow) == 2) {
               game.passed[side][0]=fromcol;
               game.passed[side][1]=fromrow+(side ? 1 : -1);
          }
          break;
     case WROOK:
     case BROOK:
          letter='R';
          if (rook_blocked(side,fromcol,fromrow,tocol,torow)) {
               tell_user(CHSBL06);
               return(0);
          }
          if (fromcol == 0 && fromrow == (side ? 0 : 7)) {
               game.castled[side][0]=1;
          }
          if (fromcol == 7 && fromrow == (side ? 0 : 7)) {
               game.castled[side][1]=1;
          }
          break;
     case WKNIGHT:
     case BKNIGHT:
          letter='N';
          if (knight_blocked(side,fromcol,fromrow,tocol,torow)) {
               tell_user(CHSBL06);
               return(0);
          }
          break;
     case WBISHOP:
     case BBISHOP:
          letter='B';
          if (bishop_blocked(side,fromcol,fromrow,tocol,torow)) {
               tell_user(CHSBL06);
               return(0);
          }
          break;
     case WQUEEN:
     case BQUEEN:
          letter='Q';
          if (queen_blocked(side,fromcol,fromrow,tocol,torow)) {
               tell_user(CHSBL06);
               return(0);
          }
          break;
     case WKING:
     case BKING:
          letter='K';
          if (king_blocked(side,fromcol,fromrow,tocol,torow)) {
               tell_user(CHSBL06);
               return(0);
          }
          game.castled[side][0]=1;
          game.castled[side][1]=1;
#ifdef GCWINNT
          if (abs(fromcol-tocol) > 1) {
#else
          if (abs(width=fromcol-tocol) > 1) {
#endif
               castle=2;
#ifdef GCWINNT
               if (fromcol-tocol == 2) {
#else
               if (width == 2) {
#endif
                    castle=1;
               }
               if (game.check[side]) {
                    tell_user(CHSBL06);
                    return(0);
               }
          }
          break;
     default:
          tell_user(CHSBL06);
          return(0);
     }
     check=is_check(fromcol,fromrow,tocol,torow,side,castle,0);
     action='-';
     if (game.passed[side][0] == tocol && game.passed[side][1] == torow) {
          if (game.board[fromcol][fromrow] == (side ? BPAWN : WPAWN)) {
               show_move(tocol,torow+(side ? -1 : 1),
                         tocol,torow+(side ? -1 : 1),EMPTY);
               game.board[tocol][torow+(side ? -1 : 1)]=EMPTY;
               action='*';
          }
     }
     if (game.board[fromcol][fromrow] == (side ? BPAWN : WPAWN)) {
          if (torow == (side ? 7 : 0)) {
               if (sameto(margv[2],option_text[2])) {
                    game.board[fromcol][fromrow]=(side ? BQUEEN : WQUEEN);
               }
               else {
                    game.board[fromcol][fromrow]=(side ? BKNIGHT : WKNIGHT);
               }
          }
     }
     if (game.board[tocol][torow]) {
          action='X';
     }
     show_move(fromcol,fromrow,tocol,torow,game.board[fromcol][fromrow]);
     game.board[tocol][torow]=game.board[fromcol][fromrow];
     game.board[fromcol][fromrow]=EMPTY;
     switch (castle) {
     case 2:
          show_move(7,(side ? 0 : 7),5,(side ? 0 : 7),(side ? BROOK : WROOK));
          game.board[5][(side ? 0 : 7)]=(side ? BROOK : WROOK);
          game.board[7][(side ? 0 : 7)]=EMPTY;
          break;
     case 1:
          show_move(0,(side ? 0 : 7),3,(side ? 0 : 7),(side ? BROOK : WROOK));
          game.board[3][(side ? 0 : 7)]=(side ? BROOK : WROOK);
          game.board[0][(side ? 0 : 7)]=EMPTY;
          break;
     }
     if (check) {
          game.check[(side ? 0 : 1)]=1;
     }
     game.check[side]=0;
     game.moves+=(side ? 0 : 1);
     game.turn=(side ? 0 : 1);
     strcpy(game.last_date,ncdate(today()));
     strcpy(game.last_time,nctime(now()));
     switch (castle) {
     case 2:
          stzcpy(game.last_move,"K  0-0 ",MOVELEN);
          break;
     case 1:
          stzcpy(game.last_move,"K 0-0-0",MOVELEN);
          break;
     default:
          sprintf(game.last_move,"%c %c%d%c%c%d",letter,fromletter,8-fromrow,
                  action,toletter,8-torow);
          break;
     }
     mate=no_moves(side);
     draw_board(1,0);
     send_board(1,game.number,0);
     draw_board(0,0);
     send_board(0,game.number,0);
     draw_board(1,1);
     send_board(1,game.number,1);
     clrmlt();
     draw_board(0,1);
     send_board(0,game.number,1);
     show_others();
     text=alczer(LINELEN);
     tomate=alczer(LINELEN);
     sprintf(text,rawmsg(CHSBL60),(side ? game.black : game.white),
             game.number);
     if (check) {
          if (!mate) {
               sprintf(tomate,rawmsg(CHSBL62),(side ? game.black : game.white),
                       (side ? game.white : game.black));
               sprintf(text,rawmsg(CHSBL61),(side ? game.black : game.white),
                       game.number);
          }
          else {
               sprintf(tomate,rawmsg(CHSBL63),(side ? game.black : game.white),
                       (side ? game.white : game.black));
               sprintf(text,rawmsg(CHSBL64),(side ? game.black : game.white),
                       game.number);
               count_result((side ? game.black : game.white),
                            (side ? game.white : game.black),0);
               game.status=OVER;
               dfaSetBlk(game_file);
               dfaUpdate(&game);
          }
          onsys((side ? game.white : game.black));
          send_others(game.number,tomate,usrnum,othusn);
     }
     else if (mate) {
          sprintf(tomate,rawmsg(CHSBL08),(side ? game.black : game.white),
                  (side ? game.white : game.black));
          sprintf(text,rawmsg(CHSBL09),(side ? game.black : game.white),
                  game.number);
          tell_user(CHSBL07);
          outmlt(usrnum);
          clrmlt();
          count_result(game.white,game.black,1);
          game.status=OVER;
          dfaSetBlk(game_file);
          dfaUpdate(&game);
          go_to(47,9);
          prfmlt(PCNTS,tomate);
          send_both(game.number,0);
          clrmlt();
          prfmlt(PCNTSR,tomate);
          send_board(0,game.number,0);
     }
     tell_opponent(game.number,(side ? game.white : game.black),text);
     dfaSetBlk(game_file);
     game.passed[(side ? 0 : 1)][0]=-1;
     game.passed[(side ? 0 : 1)][1]=-1;
     dfaUpdate(&game);
     dfaSetBlk(move_file);
     sprintf(key,"%03hd%04hd",game.number,game.moves);
     if (side == 0 || !dfaAcqEQ(&move,key,0)) {
          strcpy(move.key,key);
     }
     move.number=game.moves;
     move.game=game.number;
     if (side == 0) {
          memset(move.white,0,WORDLEN);
     }
     memset(move.black,0,WORDLEN);
     switch (castle) {
     case 2:
          strcpy((side ? move.black : move.white),"K  0-0 ");
          break;
     case 1:
          strcpy((side ? move.black : move.white),"K 0-0-0");
          break;
     default:
          sprintf((side ? move.black : move.white),"%c %c%d%c%c%d",letter,
                  fromletter,8-fromrow,action,toletter,8-torow);
          break;
     }
     if (check) {
          strcat((side ? move.black : move.white),(mate ? "++" : "+"));
     }
     if (side) {
          dfaUpdate(&move);
     }
     else {
          if (dfaAcqEQ(NULL,&move,0)) {
               dfaDelete();
          }
          dfaInsert(&move);
     }
     prfmlt(BLACKBG);
     send_both(game.number,0);
     update_info();
     send_both(game.number,1);
     go_to(0,20);
     prfmlt(BLACKBD);
     go_to(1,20);
     prfmlt(TALK);
     go_to(3,20);
     send_both(game.number,0);
     send_waiting(game.number);
     send_input(game.number);
     update_clients(game.number);
     tell_user(check ? (mate ? CHSBL10 : CHSBL11) : CHSBL12);
     free(tomate);
     free(text);
     return(0);
}

void
show_info(void)                   /* the right half of a full screen       */
{
     int i;

     setmbk(messages);
     for (i=0 ; i < 18 ; i++) {
          go_to(45,i+2);
          prfmlt(INFO1+i);
     }
     go_to(65,3);
     prfmlt(BLACKP,game.black);
     go_to(75,3);
     prfmlt(BLACKR,l2as(rating_of(game.black)));
     go_to(75,11);
     prfmlt(PRNGAM1,game.number);
     go_to(65,12);
     prfmlt(PRNTRN,(game.turn ? game.black : game.white));
     go_to(65,11);
     prfmlt(PRNTOT1,game.moves);
     go_to(65,13);
     prfmlt(PRNMOVS,game.last_move);
     go_to(65,14);
     prfmlt(PRNLMT,game.last_time);
     go_to(65,15);
     prfmlt(PRNLMD,game.last_date);
     go_to(65,16);
     prfmlt(PRNBEGD,game.begun);
     go_to(65,18);
     prfmlt(WHITEP,game.white);
     go_to(75,18);
     prfmlt(WHITER,l2as(rating_of(game.white)));
}

void
update_info(void)                 /* the same after a move                 */
{
     go_to(65,12);
     prfmlt(BEEP);
     prfmlt(PRNTRN,(game.turn ? game.black : game.white));
     go_to(65,11);
     prfmlt(PRNTOT1,game.moves);
     go_to(65,13);
     prfmlt(PRNMOVS,game.last_move);
     go_to(65,14);
     prfmlt(PRNLMT,game.last_time);
     go_to(65,15);
     prfmlt(PRNLMD,game.last_date);
}

void
create_game(                      /* set a game up and add it to the file  */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     int row;
     int col;

     dfaSetBlk(game_file);
     for (col=0 ; col < 8 ; col++) {
          for (row=0 ; row < 8 ; row++) {
               game.board[col][row]=EMPTY;
          }
     }
     for (col=0 ; col < 8 ; col++) {
          game.board[col][6]=WPAWN;
          game.board[col][1]=BPAWN;
     }
     game.board[0][7]=WROOK;
     game.board[7][7]=WROOK;
     game.board[1][7]=WKNIGHT;
     game.board[6][7]=WKNIGHT;
     game.board[2][7]=WBISHOP;
     game.board[5][7]=WBISHOP;
     game.board[3][7]=WQUEEN;
     game.board[4][7]=WKING;
     game.board[0][0]=BROOK;
     game.board[7][0]=BROOK;
     game.board[1][0]=BKNIGHT;
     game.board[6][0]=BKNIGHT;
     game.board[2][0]=BBISHOP;
     game.board[5][0]=BBISHOP;
     game.board[3][0]=BQUEEN;
     game.board[4][0]=BKING;
     game.number=number;
     memset(game.white,0,UIDSIZ);
     memset(game.black,0,UIDSIZ);
     memset(game.begun,0,DATELEN);
     memset(game.last_date,0,DATELEN);
#ifdef GCWINNT
     strcpy(game.begun,ncdate(today()));
#else
     strcpy(game.begun,"--/--/--");
#endif
     strcpy(game.last_date,"--/--/--");
     strcpy(game.white,"----------");
     strcpy(game.black,"----------");
     memset(game.last_move,0,MOVELEN);
     strcpy(game.last_move,"-------");
     game.castled[0][0]=0;
     game.castled[0][1]=0;
     game.castled[1][0]=0;
     game.castled[1][1]=0;
     game.draw=0;
     game.turn=0;
     game.unrated=0;
     game.moves=0;
     game.status=0;
     memset(game.last_time,0,DATELEN);
     strcpy(game.last_time,"00:00:00");
     dfaInsert(&game);
}

void
draw_pieces(                      /* draw the pieces on a full screen      */
#ifdef GCWINNT
SHORT number,
SHORT side)
#else
int number,
int side)
#endif
{
     int col;
     int row;

     dfaSetBlk(game_file);
     setmbk(messages);
     if (dfaAcqEQ(&game,&number,0)) {
          for (col=0 ; col < 8 ; col++) {
               for (row=0 ; row < 8 ; row++) {
                    if (game.board[col][row]) {
                         prfmlt((col%2 == 0 && row%2 == 0) || (col%2 && row%2)
                                ? WHITEB : BLACKB);
                         if (game.board[col][row] < 10) {
                              go_to((side ? 7-col : col)*5+3,
                                    (side ? 7-row : row)*2+3);
                              prfmlt(PAWN1+(game.board[col][row]-WPAWN)*2);
                              go_to((side ? 7-col : col)*5+3,
                                    (side ? 7-row : row)*2+4);
                              prfmlt(PAWN2+(game.board[col][row]-WPAWN)*2);
                         }
                         else {
                              go_to((side ? 7-col : col)*5+3,
                                    (side ? 7-row : row)*2+3);
                              prfmlt(PAWN1A+(game.board[col][row]-BPAWN)*2);
                              go_to((side ? 7-col : col)*5+3,
                                    (side ? 7-row : row)*2+4);
                              prfmlt(PAWN2A+(game.board[col][row]-BPAWN)*2);
                         }
                         outmlt(usrnum);
                    }
               }
          }
     }
}

void
show_screen(                      /* the texts of a full screen            */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     setmbk(messages);
     if (dfaAcqEQ(&game,&number,0) && usrptr->substt != 3) {
          show_info();
          ses->lines[0][0]='\0';
          ses->lines[1][0]='\0';
          ses->lines[2][0]='\0';
          ses->lines[3][0]='\0';
          list_watchers(ses->game);
     }
}

void
send_white(                       /* send to full screens of White's side  */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
int playing)
{
     setmbk(messages);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if ((othusp->state == chess_state
            && othusp->substt == number+FULLWHITE)
           || (!playing && othusp->substt == number+WAITWHITE)) {
               outmlt(othusn);
          }
     }
     clrmlt();
}

void
send_black(                       /* send to full screens of Black's side  */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
int playing)
{
     setmbk(messages);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if ((othusp->state == chess_state
            && othusp->substt == number+FULLBLACK)
           || (!playing && othusp->substt == number+WAITBLACK)) {
               outmlt(othusn);
          }
     }
     clrmlt();
}

void
send_both(                        /* send to all full screens              */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
int playing)
{
     setmbk(messages);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if ((othusp->state == chess_state
            && othusp->substt == number+FULLWHITE)
           || othusp->substt == number+FULLBLACK
           || (!playing && othusp->substt == number+WAITWHITE)
           || (!playing && othusp->substt == number+WAITBLACK)) {
               outmlt(othusn);
          }
     }
     clrmlt();
}

void
send_waiting(                     /* tell who has a list on the screen     */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     setmbk(messages);
     prfmlt(PRSENT);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if (othusp->state == chess_state
           && (othusp->substt == number+WAITBLACK
            || othusp->substt == number+WAITWHITE)) {
               outmlt(othusn);
          }
     }
     clrmlt();
}

void
tell_game(                        /* tell who is in a game                 */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
int except,
int message,
...)
{
     va_list args;
     char *format;
     char *text;

     text=alczer(TEXTLEN);
     setmbk(messages);
     format=rawmsg(message);
     va_start(args,message);
     vsprintf(text,format,args);
     send_game(number,except,text);
     free(text);
}

void
send_game(                        /* send a text to who is in a game       */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
int except,
char *text)
{
     int i;

     setmbk(messages);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if (othusp->state == chess_state && othusn != except) {
               if (oth->game == number && othusp->substt > FULLWHITE) {
                    strcpy(oth->lines[3],oth->lines[2]);
                    strcpy(oth->lines[2],oth->lines[1]);
                    strcpy(oth->lines[1],oth->lines[0]);
                    sprintf(oth->lines[0],"\33[K%s",text);
                    for (i=3 ; i >= 0 ; i--) {
                         go_to(1,24-i);
                         prfmlt(PCNTS,oth->lines[i]);
                         go_to(3,20);
                         outmlt(othusn);
                    }
#ifdef GCWINNT
                    clrmlt();
#endif
               }
#ifdef GCWINNT
               else if (oth->game == number) {
#else
               else {
                    if (oth->game != number) {
                         continue;
                    }
#endif
                    prfmlt(ASTPCNTS,text);
                    outmlt(othusn);
#ifdef GCWINNT
                    clrmlt();
#endif
               }
#ifndef GCWINNT
               clrmlt();
#endif
          }
     }
     send_clients(number,text,except,-1);
     clrmlt();
}

void
send_others(                      /* the same, except to two users         */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
char *text,
int except,
int except2)
{
     int i;

     setmbk(messages);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if (othusp->state == chess_state && othusn != except
           && othusn != except2) {
               if (oth->game == number && othusp->substt > FULLWHITE) {
                    strcpy(oth->lines[3],oth->lines[2]);
                    strcpy(oth->lines[2],oth->lines[1]);
                    strcpy(oth->lines[1],oth->lines[0]);
                    sprintf(oth->lines[0],"\33[K%s",text);
                    for (i=3 ; i >= 0 ; i--) {
                         go_to(1,24-i);
                         prfmlt(PCNTS,oth->lines[i]);
                         go_to(3,20);
                         outmlt(othusn);
                    }
#ifdef GCWINNT
                    clrmlt();
#endif
               }
#ifdef GCWINNT
               else if (oth->game == number) {
#else
               else {
                    if (oth->game != number) {
                         continue;
                    }
#endif
                    prfmlt(ASTPCNTS,text);
                    outmlt(othusn);
#ifdef GCWINNT
                    clrmlt();
#endif
               }
#ifndef GCWINNT
               clrmlt();
#endif
          }
     }
     send_clients(number,text,except,except2);
     clrmlt();
}

void
tell_user(                        /* tell the user                         */
int message,
...)
{
     va_list args;
     char *format;
     char *text;

     text=alczer(TEXTLEN);
     setmbk(messages);
     format=rawmsg(message);
     va_start(args,message);
     vsprintf(text,format,args);
     show_text(text);
     free(text);
}

void
show_text(                        /* show a text to the user               */
char *text)
{
     int i;

     if (usrptr->flags&ISGCSU) {
          stlcpy(client_text,text,CLTEXT);
     }
     else if (usrptr->state != chess_state || usrptr->substt < FULLWHITE) {
          if (usrptr->state != chess_state) {
               prfmlt(RETURN);
          }
          prfmlt(PCNTSR,text);
     }
     else {
          strcpy(ses->lines[3],ses->lines[2]);
          strcpy(ses->lines[2],ses->lines[1]);
          strcpy(ses->lines[1],ses->lines[0]);
          sprintf(ses->lines[0],"\33[K%s",text);
          for (i=3 ; i >= 0 ; i--) {
               go_to(1,24-i);
               prfmlt(PCNTS,ses->lines[i]);
          }
          go_to(0,20);
          prfmlt(BLACKBD);
          go_to(1,20);
          prfmlt(TALK);
          go_to(3,20);
     }
}

void
tell_all(                         /* tell everyone in the module           */
int message,
...)
{
     va_list args;
     char *format;
     char *text;
     int i;

     text=alczer(TEXTLEN);
     setmbk(messages);
     format=rawmsg(message);
     va_start(args,message);
     vsprintf(text,format,args);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if (othusp->state == chess_state) {
               if (othusp->substt >= FULLWHITE && othusp->substt < WAITEND
                && othusn != usrnum) {
                    strcpy(oth->lines[3],oth->lines[2]);
                    strcpy(oth->lines[2],oth->lines[1]);
                    strcpy(oth->lines[1],oth->lines[0]);
                    sprintf(oth->lines[0],"\33[K%s",text);
                    for (i=3 ; i >= 0 ; i--) {
                         go_to(4,24-i);
                         prfmlt(PCNTS,oth->lines[i]);
                    }
                    go_to(3,20);
                    outmlt(othusn);
                    clrmlt();
               }
               else if (othusn != usrnum) {
                    prfmlt(RETURN);
                    prfmlt(PCNTSR,text);
                    outmlt(othusn);
               }
          }
     }
     send_clients(-1,text,usrnum,-1);
     clrmlt();
     free(text);
}

void
save_player(                      /* write the user's record               */
char *userid)
{
     char key[UIDSIZ];

     dfaSetBlk(player_file);
     stzcpy(key,userid,UIDSIZ);
     if (dfaAcqEQ(NULL,key,0)) {
          dfaUpdate(&ses->player);
     }
}

ULONG
average_rating(                   /* rating after fewer than 20 games      */
ULONG points,
#ifdef GCWINNT
SHORT wins,
SHORT losses,
SHORT finished)
#else
int wins,
int losses,
int finished)
#endif
{
#ifdef GCWINNT
     return(finished == 0 ? 0 : (points+(wins-losses)*400)/(long)finished);
#else
     if (finished == 0) {
          return(0);
     }
     return((points+(wins-losses)*400)/(long)finished);
#endif
}

ULONG
new_rating(                       /* rating after a game against opponent  */
long rating,
long opponent,
#ifdef GCWINNT
SHORT result)                     /*   0 = lost, 1 = drawn, 2 = won        */
#else
int result)                       /*   0 = lost, 1 = drawn, 2 = won        */
#endif
{
     long expected;
     long power;
     long factor;
#ifdef GCWINNT
     int i;
#else
     unsigned i;
#endif

     expected=(opponent-rating)/400L;
     for (i=0,power=1 ; i < expected ; i++) {
          power*=10;
     }
     power+=1;
     if (rating < 2100) {
          factor=3200;
     }
     else if (rating > 2099 && rating < 2400) {
          factor=2400;
     }
     else {
          factor=1600;
     }
     rating*=100;
     result*=50;
     return((rating+factor*(result-power))/100);
}

void
count_result(                     /* enter a result in the ratings         */
char *winner,
char *loser,
#ifdef GCWINNT
SHORT draw)
#else
int draw)
#endif
{
     ULONG winner_rating;
     ULONG loser_rating;
     ULONG before;
     char key[UIDSIZ];

     dfaSetBlk(player_file);
     stzcpy(key,winner,UIDSIZ);
     dfaAcqEQ(&ses->player,key,0);
     winner_rating=ses->player.rating;
     if (winner_rating < 1000) {
          winner_rating=1000;
     }
     stzcpy(key,loser,UIDSIZ);
     if (dfaAcqEQ(&ses->player,key,0)) {
          ses->player.games--;
          if (!game.unrated) {
               loser_rating=ses->player.rating;
               if (loser_rating < 1000) {
                    loser_rating=1000;
               }
               ses->player.finished++;
               if (!draw) {
#ifdef GCWINNT
                    ses->player.losses+=1;
#else
                    ses->player.losses++;
#endif
               }
               else {
#ifdef GCWINNT
                    ses->player.draws+=1;
#else
                    ses->player.draws++;
#endif
               }
               if (ses->player.finished < 20) {
                    ses->player.points+=winner_rating;
                    before=ses->player.rating;
                    ses->player.rating=average_rating(ses->player.points,
                         ses->player.wins,ses->player.losses,
                         ses->player.finished);
                    if (ses->player.rating > before) {
                         ses->player.rating=before;
                         ses->player.points-=winner_rating;
                         ses->player.points+=before;
                    }
               }
               else {
                    ses->player.rating=new_rating(ses->player.rating,
                         winner_rating,(draw ? 1 : 0));
                    if (ses->player.rating < ses->player.lowest) {
                         ses->player.rating=ses->player.lowest;
                    }
                    if (ses->player.rating-100 > ses->player.lowest) {
                         ses->player.lowest=ses->player.rating-100;
                    }
               }
          }
          dfaUpdate(&ses->player);
     }
     stzcpy(key,winner,UIDSIZ);
     if (dfaAcqEQ(&ses->player,key,0)) {
          ses->player.games--;
          if (!game.unrated) {
               ses->player.finished++;
               if (!draw) {
#ifdef GCWINNT
                    ses->player.wins+=1;
#else
                    ses->player.wins++;
#endif
               }
               else {
#ifdef GCWINNT
                    ses->player.draws+=1;
#else
                    ses->player.draws++;
#endif
               }
               if (ses->player.finished < 20) {
                    ses->player.points+=loser_rating;
                    before=ses->player.rating;
                    ses->player.rating=average_rating(ses->player.points,
                         ses->player.wins,ses->player.losses,
                         ses->player.finished);
                    if (ses->player.rating < before) {
                         ses->player.rating=before;
                         ses->player.points-=loser_rating;
                         ses->player.points+=before;
                    }
               }
               else {
                    ses->player.rating=new_rating(ses->player.rating,
                         loser_rating,(draw ? 1 : 2));
                    if (ses->player.rating < ses->player.lowest) {
                         ses->player.rating=ses->player.lowest;
                    }
                    if (ses->player.rating-100 > ses->player.lowest) {
                         ses->player.lowest=ses->player.rating-100;
                    }
               }
          }
          dfaUpdate(&ses->player);
     }
     load_player();
}

void
load_player(void)                 /* read the user's record, or start one  */
{
     dfaSetBlk(player_file);
     if (!dfaAcqEQ(&ses->player,usaptr->userid,0)) {
          memset(&ses->player,0,sizeof(struct player));
          ses->player.ansi=0;
          ses->player.scroll=1;
          if (usaptr->ansifl&ANSON) {
               ses->player.ansi=1;
          }
          ses->player.rating=1000;
          ses->player.points=0;
          ses->player.wins=0;
          ses->player.losses=0;
          ses->player.draws=0;
          ses->player.announce=1;
          ses->player.game=0;
          ses->player.games=0;
          ses->player.finished=0;
          strcpy(ses->player.userid,usaptr->userid);
          dfaInsert(&ses->player);
     }
}

int
take_seat(                        /* join a game that waits for a player   */
char *userid,
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     char key[UIDSIZ];

     setmbk(messages);
     if (ses->player.games >= max_games) {
          prfmlt(ATMAX,max_games);
          return(0);
     }
     stzcpy(key,userid,UIDSIZ);
     dfaSetBlk(game_file);
     if (dfaAcqEQ(&game,&number,0)) {
          switch (game.status) {
          case WANTBLACK:
          case WANTWHITE:
               if (!sameas(game.black,usaptr->userid)
                && !sameas(game.white,usaptr->userid)) {
#ifndef GCWINNT
                    strcpy(game.begun,ncdate(today()));
#endif
                    strcpy(game.last_date,ncdate(today()));
                    ses->side=0;
                    if (game.status == WANTBLACK) {
                         stzcpy(game.black,key,UIDSIZ);
                         if (!ses->rip) {
                              ses->side=1;
                         }
                    }
                    else {
                         stzcpy(game.white,key,UIDSIZ);
                    }
                    game.status=PLAYING;
                    dfaUpdate(&game);
                    update_clients(game.number);
                    return(1);
               }
               tell_user(CHSBL13);
               break;
          case 0:
               tell_user(CHSBL14);
               break;
          case PLAYING:
               tell_user(CHSBL15);
               break;
          default:
               tell_user(CHSBL16);
               break;
          }
     }
     return(0);
}

void
draw_white(                       /* draw a move, seen from White          */
int fromcol,
int fromrow,
int tocol,
int torow,
int piece)
{
     int i;
     int row;

     setmbk(messages);
     for (i=0 ; i < 2 ; i++) {
          go_to(fromcol*5+3,fromrow*2+i+3);
          if (fromcol == 0 || fromcol == 2 || fromcol == 4 || fromcol == 6) {
               if (fromrow == 0 || fromrow == 2 || fromrow == 4
                || fromrow == 6) {
                    prfmlt(WHITE);
               }
               else {
                    prfmlt(BLACK);
               }
          }
          else {
               if (fromrow == 0 || fromrow == 2 || fromrow == 4
                || fromrow == 6) {
                    prfmlt(BLACK);
               }
               else {
                    prfmlt(WHITE);
               }
          }
     }
     go_to(tocol*5+3,torow*2+3);
     if (piece < 10) {
          i=tocol;
          row=torow;
          if (i == 0 || i == 2 || i == 4 || i == 6) {
               if (row == 0 || row == 2 || row == 4 || row == 6) {
                    prfmlt(WHITEB);
               }
               else {
                    prfmlt(BLACKB);
               }
          }
          else {
               if (row == 0 || row == 2 || row == 4 || row == 6) {
                    prfmlt(BLACKB);
               }
               else {
                    prfmlt(WHITEB);
               }
          }
          prfmlt(PAWN1+(piece-WPAWN)*2);
          go_to(tocol*5+3,torow*2+4);
          prfmlt(PAWN2+(piece-WPAWN)*2);
     }
     else {
          prfmlt(PAWN1A+(piece-BPAWN)*2);
          go_to(tocol*5+3,torow*2+4);
          prfmlt(PAWN2A+(piece-BPAWN)*2);
     }
}

void
draw_black(                       /* draw a move, seen from Black          */
int fromcol,
int fromrow,
int tocol,
int torow,
int piece)
{
     int i;
     int row;

     setmbk(messages);
     for (i=0 ; i < 2 ; i++) {
          go_to((7-fromcol)*5+3,(7-fromrow)*2+i+3);
          prfmlt((fromcol%2 == 0 && fromrow%2 == 0)
                 || (fromcol%2 && fromrow%2) ? WHITE : BLACK);
     }
     go_to((7-tocol)*5+3,(7-torow)*2+3);
     if (piece < 10) {
          i=tocol;
          row=torow;
          prfmlt((i%2 == 0 && row%2 == 0) || (i%2 && row%2)
                 ? WHITEB : BLACKB);
          if (i%2) {
               prfmlt(PAWN1+(piece-WPAWN)*2);
               go_to((7-tocol)*5+3,(7-torow)*2+4);
               prfmlt(PAWN2+(piece-WPAWN)*2);
          }
     }
     else {
          prfmlt(PAWN1A+(piece-BPAWN)*2);
          go_to((7-tocol)*5+3,(7-torow)*2+4);
          prfmlt(PAWN2A+(piece-BPAWN)*2);
     }
}

void
go_to(                            /* move the cursor                       */
int col,
int row)
{
     prfmlt(GOTOXY,row,col);
}

void
list_moves(                       /* list 14 moves of a game               */
#ifdef GCWINNT
SHORT number,
SHORT first)
#else
int number,
int first)
#endif
{
#ifdef GCWINNT
     SHORT i;
#else
     int i;
#endif
     char key[KEYLEN];

     setmbk(messages);
     dfaSetBlk(game_file);
     dfaAcqEQ(&game,&number,0);
     if (usrptr->substt > FULLWHITE) {
          for (i=0 ; i < 18 ; i++) {
               go_to(45,i+2);
               prfmlt(LIST1+i);
          }
     }
     else {
          prfmlt(LISTRIP);
          prfmlt(LISTM,game.white,game.black);
     }
     dfaSetBlk(move_file);
     if (usrptr->substt > FULLWHITE) {
          go_to(53,3);
          prfmlt(WHITEP,game.white);
          go_to(67,3);
          prfmlt(BLACKP,game.black);
     }
     for (i=0 ; i < 14 ; i++) {
          memset(key,0,KEYLEN);
          sprintf(key,"%03hd%04hd",number,first+i);
          if (dfaAcqEQ(&move,key,0)) {
               if (usrptr->substt > FULLWHITE) {
                    go_to(47,i+5);
               }
               else {
                    prfmlt(SPACE2);
               }
               prfmlt(LSTMOVB,first+i);
               if (usrptr->substt > FULLWHITE) {
                    go_to(52,i+5);
               }
               else {
                    prfmlt(SPACE5);
               }
               prfmlt(LSTMOV2,move.white);
               if (usrptr->substt > FULLWHITE) {
                    go_to(65,i+5);
               }
               else {
                    prfmlt(SPACE3);
               }
               prfmlt(LSTMOV3,move.black);
          }
     }
     if (usrptr->substt < FULLWHITE) {
          prfmlt(RETURN);
     }
     prfmlt(ENDING);
}

void
scan_users(                       /* who is on, in which game              */
int full)
{
     int count;
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     setmbk(messages);
     if (full == 1) {
          for (count=0 ; count < 18 ; count++) {
               go_to(45,count+2);
               prfmlt(SCAN1+count);
          }
     }
     if (!full) {
          prfmlt(SCANIT1);
     }
     count=0;
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          othuap=uacoff(othusn);
          if ((othusp->state == chess_state
            && ((count < 14 && full == 1) || !full))
           || ((othusp->flags&ISGCSU) && client_game[othusn])) {
               if (full == 1) {
                    go_to(47,count+5);
               }
               else {
                    prfmlt(SPACE1);
               }
               prfmlt(SCANME1,othusn);
               if (full == 1) {
                    go_to(52,count+5);
               }
               else {
                    prfmlt(SPACE1);
               }
               prfmlt(SCANME2,othuap->userid);
               if (full == 1) {
                    go_to(62,count+5);
               }
               else {
                    prfmlt(SPACE1);
               }
               if (othusp->flags&ISGCSU) {
                    number=client_game[othusn];
               }
               else {
                    number=oth->game;
               }
               if (!number) {
                    prfmlt(MMAIN);
               }
               else {
                    prfmlt(GAME,number);
               }
               count++;
          }
     }
     prfmlt(RETURN);
}

int
start_game(void)                  /* START: a new game                     */
{
     int i;
     int black;
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     int last;
     char userid[UIDSIZ];

     dfaSetBlk(game_file);
     setmbk(messages);
     stzcpy(userid,usaptr->userid,UIDSIZ);
     black=0;
     ses->side=0;
     if (ses->player.games >= max_games) {
          prfmlt(ATMAX,max_games);
          return(0);
     }
     else {
          if (margc == 2) {
               if (!ses->rip) {
                    ses->side=1;
               }
               if (sameto(margv[1],"black")) {
                    black=1;
               }
          }
          number=1;
          if (dfaAcqHI(&game,0)) {
               last=game.number+1;
               number=last;
               for (i=1 ; i < last ; i++) {
                    if (!dfaQueryEQ(&i,0)) {
                         number=i;
                         break;
                    }
               }
          }
          create_game(number);
          dfaAcqEQ(&game,&number,0);
          stzcpy((black ? game.black : game.white),userid,UIDSIZ);
          game.status=(black ? WANTWHITE : WANTBLACK);
          dfaUpdate(&game);
          ses->game=game.number;
          ses->player.games++;
          save_player(usaptr->userid);
          if (usrptr->state == chess_state) {
               usrptr->substt=ses->game+LINEWHITE;
               if (ses->side) {
                    usrptr->substt-=LINEWHITE;
               }
          }
          tell_all(CHSBL58,usaptr->userid,game.number);
          return(1);
     }
}

void
show_high(                        /* the high score list                   */
int full)
{
     int i;
     int first;

     setmbk(messages);
     dfaSetBlk(player_file);
     if (full == 1) {
          for (i=0 ; i < 15 ; i++) {
               go_to(45,i+2);
               prfmlt(BEST1+i);
          }
     }
     else {
          prfmlt(HIGHS);
     }
     if (dfaAcqHI(&ses->player,1)) {
          first=0;
          if (ses->player.finished) {
               first++;
               if (full == 1) {
                    go_to(47,5);
               }
               prfmlt(HIUID,ses->player.userid);
               if (full == 1) {
                    go_to(59,5);
               }
               else {
                    prfmlt(SPACE4);
               }
               prfmlt(HIRAT,l2as(ses->player.rating));
               if (full == 1) {
                    go_to(65,5);
               }
               else {
                    prfmlt(SPACE4);
               }
               prfmlt(HIWINS1,ses->player.wins);
               if (full == 1) {
                    go_to(70,5);
               }
               else {
                    prfmlt(SPACE4);
               }
               prfmlt(HILOSS1,ses->player.losses);
               if (full == 1) {
                    go_to(75,5);
               }
               else {
                    prfmlt(SPACE4);
               }
               prfmlt(HITIES1,ses->player.draws);
          }
          for (i=first ; i < HIGHROWS ; i++) {
               if (dfaQueryPR()) {
                    dfaAbsRec(&ses->player,1);
                    if (!ses->player.finished) {
                         i--;
                    }
                    else {
                         if (full == 1) {
                              go_to(47,i+5);
                         }
                         prfmlt(HIUID,ses->player.userid);
                         if (full == 1) {
                              go_to(59,i+5);
                         }
                         else {
                              prfmlt(SPACE4);
                         }
                         prfmlt(HIRAT,l2as(ses->player.rating));
                         if (full == 1) {
                              go_to(65,i+5);
                         }
                         else {
                              prfmlt(SPACE4);
                         }
                         prfmlt(HIWINS1,ses->player.wins);
                         if (full == 1) {
                              go_to(70,i+5);
                         }
                         else {
                              prfmlt(SPACE4);
                         }
                         prfmlt(HILOSS1,ses->player.losses);
                         if (full == 1) {
                              go_to(75,i+5);
                         }
                         else {
                              prfmlt(SPACE4);
                         }
                         prfmlt(HITIES1,ses->player.draws);
                    }
               }
          }
     }
     load_player();
}

void
delete_moves(                     /* delete the moves of a game            */
#ifdef GCWINNT
SHORT number,
SHORT moves)
#else
int number,
int moves)
#endif
{
#ifdef GCWINNT
     SHORT i;
#else
     int i;
#endif
     char key[KEYLEN];

     dfaSetBlk(move_file);
#ifdef GCWINNT
     for (i=1 ; i <= moves+1 ; i++) {
#else
     for (i=1 ; (moves+1) >= i ; i++) {
#endif
          sprintf(key,"%03hd%04hd",number,i);
          if (dfaAcqEQ(NULL,key,0)) {
               dfaDelete();
          }
     }
}

void
drop_game(                        /* a game of these two is gone           */
char *white,
char *black)
{
     char key[UIDSIZ];

     dfaSetBlk(player_file);
     stzcpy(key,black,UIDSIZ);
     if (dfaAcqEQ(&player,key,0)) {
          player.games--;
          dfaUpdate(&player);
     }
     stzcpy(key,white,UIDSIZ);
     if (dfaAcqEQ(&player,key,0)) {
          player.games--;
          dfaUpdate(&player);
     }
}

ULONG
rating_of(                        /* rating of a user                      */
char *userid)
{
     ULONG rating;
     char key[UIDSIZ];

     dfaSetBlk(player_file);
     stzcpy(key,userid,UIDSIZ);
     rating=(dfaAcqEQ(&ses->player,key,0) ? ses->player.rating : 0L);
     dfaRstBlk();
     return(rating);
}

void
draw_labels(                      /* the edge of the board, the names      */
#ifdef GCWINNT
SHORT side)
#else
int side)
#endif
{
     int i;

     setmbk(messages);
     for (i=1 ; i < 9 ; i++) {
          go_to(0,i*2+2);
          prfmlt(FLIP1,(side ? i : 9-i));
          go_to((i-1)*5+4,19);
          prfmlt(FLIP2,(side ? 'I'-i : i+'A'-1));
          outmlt(usrnum);
     }
     go_to(45,3);
     prfmlt(side ? WINFO : BINFO);
     go_to(65,3);
     prfmlt((side ? WHITEP : BLACKP),(side ? game.white : game.black));
     go_to(75,3);
     prfmlt(SPACE4);
     go_to(75,3);
     prfmlt((side ? WHITER : BLACKR),
            l2as(rating_of((side ? game.white : game.black))));
     go_to(45,18);
     prfmlt(side ? BINFO : WINFO);
     go_to(65,18);
     prfmlt((side ? BLACKP : WHITEP),(side ? game.black : game.white));
     go_to(75,18);
     prfmlt(SPACE4);
     go_to(75,18);
     prfmlt((side ? BLACKR : WHITER),
            l2as(rating_of((side ? game.black : game.white))));
}

void
list_present(void)                /* who else is in the module             */
{
#ifdef GCWINNT
     USHORT total;
     USHORT count;
#else
     unsigned total;
     unsigned count;
#endif
     char *text;

     text=alczer(LISTLEN);
     setmbk(messages);
     total=count=0;
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if (othusp->state == chess_state && othusn != usrnum) {
               total++;
          }
     }
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          othuap=uacoff(othusn);
          if (othusp->state == chess_state && othusn != usrnum) {
               if ((strlen(text)+strlen(othuap->userid)) > 75) {
                    show_text(text);
                    text[0]='\0';
               }
               strcat(text,othuap->userid);
               count++;
               if (count+1 < total) {
                    strcat(text,", ");
               }
               else if (count < total) {
                    strcat(text," and ");
               }
          }
     }
     if (strlen(text)+30 > 75) {
          show_text(text);
          text[0]='\0';
     }
     strcat(text,getMsgBlk(total ? (total != 1 ? ONLY3 : ONLY2) : ONLY1));
     show_text(text);
     free(text);
}

void
list_watchers(                    /* who else is in this game              */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     int total;
     int count;
     char *text;

     text=alczer(LISTLEN);
     setmbk(messages);
     total=count=0;
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if ((othusp->state == chess_state || (othusp->flags&ISGCSU))
           && othusn != usrnum
           && (othusp->substt == number || othusp->substt == number+LINEWHITE
            || othusp->substt == number+FULLWHITE
            || othusp->substt == number+FULLBLACK
            || othusp->substt == number+WAITWHITE
            || othusp->substt == number+WAITBLACK
            || othusp->substt == number+WAITEND
            || ((othusp->flags&ISGCSU) && client_game[othusn] == number))) {
               total++;
          }
     }
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          othuap=uacoff(othusn);
          if ((othusp->state == chess_state || (othusp->flags&ISGCSU))
           && othusn != usrnum
           && (othusp->substt == number || othusp->substt == number+LINEWHITE
            || othusp->substt == number+FULLWHITE
            || othusp->substt == number+FULLBLACK
            || othusp->substt == number+WAITWHITE
            || othusp->substt == number+WAITBLACK
            || othusp->substt == number+WAITEND
            || ((othusp->flags&ISGCSU) && client_game[othusn] == number))) {
               if ((strlen(text)+strlen(othuap->userid)) > 79) {
                    show_text(text);
                    text[0]='\0';
               }
               strcat(text,othuap->userid);
               count++;
               if (count+1 < total) {
                    strcat(text,", ");
               }
               else if (count < total) {
                    strcat(text," and ");
               }
          }
     }
     if (strlen(text)+35 > 79) {
          show_text(text);
          text[0]='\0';
     }
     if (total) {
          show_text(text);
     }
     tell_user((total ? (total != 1 ? CHSBL19 : CHSBL18) : CHSBL17),number);
     free(text);
}

void
show_board(void)                  /* BOARD: the board of the user's game   */
{
     setmbk(messages);
     dfaSetBlk(game_file);
     dfaAcqEQ(&game,&ses->game,0);
     if (!ses->rip && (usrptr->substt > FULLWHITE || !ses->player.scroll)) {
#ifdef GCWINNT
          btupmt(usrnum,0);
          btumil(usrnum,65);
#else
          BTUPMT(usrnum,0);
          BTUMIL(usrnum,65);
#endif
          usrptr->substt=ses->game+FULLWHITE;
          if (ses->side) {
               usrptr->substt=ses->game+FULLBLACK;
          }
          prfmlt(MAIN);
          outmlt(usrnum);
          draw_pieces(ses->game,ses->side);
          show_screen(ses->game);
          if (ses->side) {
               draw_labels(1);
          }
          go_to(1,20);
          prfmlt(TALK);
          go_to(3,20);
     }
     else {
          draw_board(ses->player.ansi,ses->side);
     }
}

void
draw_board(                       /* the board in lines                    */
#ifdef GCWINNT
SHORT ansi,
SHORT side)
#else
int ansi,
int side)
#endif
{
     int i;
     int j;
     int piece;
     char names[2][UIDSIZ];
     char lines[8][80];

     setmbk(messages);
     if (!loaded) {
          for (i=0 ; i < 19 ; i++) {
               piece_text[i]=alcdup(rawmsg(CHSPC00+i));
          }
          rated_text[0]=alcdup(rawmsg(CHSBL67));
          rated_text[1]=alcdup(rawmsg(CHSBL68));
          for (i=0 ; i < 8 ; i++) {
               line_text[i]=alcdup(rawmsg(CHSLN00+i));
          }
          loaded=1;
     }
     if (!side && !no_squares) {
          for (i=0 ; i < 8 ; i++) {
               for (j=0 ; j < 8 ; j++) {
                    piece=game.board[i][j];
                    draw_square(i,j,piece);
               }
          }
     }
     strcpy(names[0],game.white);
     strcpy(names[1],game.black);
     if (!side) {
          prfmlt(RIPBLACK,game.black);
          prfmlt(RIPWHITE,game.white);
          prfmlt(RIPTOT1,game.moves);
          prfmlt(RIPDAT,game.last_date);
          prfmlt(RIPTIM,game.last_time);
          prfmlt(RIPLMV,game.last_move);
          prfmlt(RIPGAM1,game.number);
          prfmlt(game.turn ? RIPBT : RIPWT);
          prfmlt(RIPEND);
     }
     sprintf(lines[0],line_text[0],game.black);
     sprintf(lines[1],line_text[1],game.number);
     sprintf(lines[2],line_text[2],names[game.turn]);
     sprintf(lines[3],line_text[3],game.last_move,game.moves);
     sprintf(lines[4],line_text[4],game.last_time,game.last_date);
     sprintf(lines[5],line_text[5],game.begun);
     sprintf(lines[6],line_text[6],rated_text[game.unrated]);
     sprintf(lines[7],line_text[7],game.white);
     if (ansi) {
          prfmlt(TOPA);
          if (side) {
               for (j=7 ; j >= 0 ; j--) {
                    prfmlt(B1,8-j);
                    for (i=7 ; i >= 0 ; i--) {
                         prfmlt(MIDA,piece_text[game.board[i][j]]);
                    }
                    prfmlt(B2,lines[j]);
                    if (j) {
                         prfmlt(MIDB);
                    }
               }
               prfmlt(BOTB);
          }
          else {
               for (i=0 ; i < 8 ; i++) {
                    prfmlt(B1,8-i);
                    for (j=0 ; j < 8 ; j++) {
                         prfmlt(MIDA,piece_text[game.board[j][i]]);
                    }
                    prfmlt(B2,lines[i]);
                    if (i != 7) {
                         prfmlt(MIDB);
                    }
               }
               prfmlt(BOTA);
          }
     }
     else if (side) {
          prfmlt(B3,lines[1],lines[6],lines[7]);
          prfmlt(TOPA1);
          for (j=7 ; j >= 0 ; j--) {
               prfmlt(B4,8-j);
               for (i=7 ; i >= 0 ; i--) {
                    prfmlt(MIDA1,piece_text[game.board[i][j]]);
               }
               if (j) {
                    prfmlt(MIDB1);
               }
          }
          prfmlt(BOTB1);
          prfmlt(B5,lines[0],lines[2],lines[3]);
     }
     else {
          prfmlt(B3,lines[6],lines[1],lines[0]);
          prfmlt(TOPA1);
          for (i=0 ; i < 8 ; i++) {
               prfmlt(B4,8-i);
               for (j=0 ; j < 8 ; j++) {
                    prfmlt(MIDA1,piece_text[game.board[j][i]]);
               }
               if (i != 7) {
                    prfmlt(MIDB1);
               }
          }
          prfmlt(BOTA1);
          prfmlt(B5,lines[7],lines[2],lines[3]);
     }
}

void
join_game(void)                   /* JOIN: play the open game              */
{
     if (ses->player.games >= max_games) {
          tell_user(CHSBL20);
     }
     else if (take_seat(usaptr->userid,ses->game) == 1) {
          if (usrptr->substt > FULLWHITE && ses->side) {
               usrptr->substt=ses->game+FULLBLACK;
          }
          else if (ses->side) {
               usrptr->substt-=LINEWHITE;
          }
          tell_game(game.number,usrnum,CHSBL45,usaptr->userid,game.number);
          prfmlt(RIPBLACK,game.black);
          prfmlt(RIPWHITE,game.white);
          send_board(1,ses->game,2);
          show_board();
          load_player();
          ses->player.games++;
          save_player(usaptr->userid);
     }
}

void
show_help(void)                   /* ?: help                               */
{
     if (usrptr->substt < FULLWHITE) {
          prfmlt(HELPIT1);
     }
}

void
do_scan(void)                     /* SCAN: who is playing                  */
{
     if (usrptr->substt > FULLWHITE) {
          scan_users(1);
          go_to(0,20);
          prfmlt(BLACKBD);
          go_to(1,20);
          prfmlt(TALK);
          go_to(3,20);
          prfmlt(PRSENT);
          usrptr->substt=ses->game+WAITWHITE;
          if (ses->side) {
               usrptr->substt=ses->game+WAITBLACK;
          }
     }
     else {
          scan_users(0);
     }
     outmlt(usrnum);
}

void
do_high(void)                     /* HIGH: the ten best players            */
{
     int i;

     if (usrptr->substt > FULLWHITE) {
          show_high(1);
          setmbk(messages);
          for (i=15 ; i < 20 ; i++) {
               go_to(45,i+2);
               prfmlt(BLACKBD);
          }
          go_to(0,20);
          prfmlt(BLACKBD);
          go_to(1,20);
          prfmlt(TALK);
          go_to(3,20);
          prfmlt(PRSENT);
          usrptr->substt=ses->game+WAITWHITE;
          if (ses->side) {
               usrptr->substt=ses->game+WAITBLACK;
          }
     }
     else {
          show_high(0);
     }
     outmlt(usrnum);
}

void
flip_board(void)                  /* FLIP: see the board from the other side*/
{
     if (usrptr->substt > FULLWHITE) {
          clear_pieces(ses->side);
          ses->side=!ses->side;
          usrptr->substt=ses->game+(ses->side ? FULLBLACK : FULLWHITE);
          draw_pieces(ses->game,ses->side);
          draw_labels(ses->side);
     }
     else {
          ses->side=!ses->side;
          usrptr->substt+=(ses->side ? -LINEWHITE : LINEWHITE);
          prfmlt(ses->side ? FLIPPED : FLIP);
     }
}

void
toggle_full(void)                 /* FULL: full screen or lines            */
{
     load_player();
     if (!ses->player.scroll) {
          ses->player.scroll=1;
          ses->side=0;
          dfaUpdate(&ses->player);
          if (ses->game) {
               usrptr->substt=ses->game+LINEWHITE;
               prfmlt(CLS);
               show_board();
          }
          else {
               prfmlt(SCROLL2);
          }
          if (!ses->rip) {
#ifdef GCWINNT
               btupmt(usrnum,':');
#else
               BTUPMT(usrnum,':');
#endif
          }
     }
     else {
          ses->player.scroll=0;
          dfaUpdate(&ses->player);
          ses->side=0;
          if (ses->game) {
#ifdef GCWINNT
               btupmt(usrnum,0);
#else
               BTUPMT(usrnum,0);
#endif
               usrptr->substt=ses->game+FULLWHITE;
               show_board();
          }
          else {
               prfmlt(SCROLL);
          }
     }
}

void
show_score(void)                  /* SCORE: rating of a user               */
{
     char userid[UIDSIZ];
     struct player record;

     if (margc == 1) {
          load_player();
          tell_user(CHSBL22,ses->player.rating,ses->player.wins,
                    ses->player.losses,ses->player.draws,
                    ses->player.finished,ses->player.games);
     }
     else {
          rstrin();
          stzcpy(userid,margv[1],UIDSIZ);
          dfaSetBlk(player_file);
          if (dfaAcqEQ(&record,userid,0)) {
               tell_user(CHSBL21,record.userid);
               tell_user(CHSBL22,record.rating,record.wins,record.losses,
                         record.draws,record.finished,record.games);
          }
          else {
               prfmlt(RATING4);
          }
     }
}

void
do_list(                          /* LIST: the moves of a game             */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     if (usrptr->substt > FULLWHITE && usrptr->state == chess_state) {
          if (margc < 2) {
               go_to(47,9);
               prfmlt(FORMAT);
          }
          else {
               list_moves(number,atol(margv[1]));
               go_to(0,20);
               prfmlt(BLACKBD);
               go_to(1,20);
               prfmlt(TALK);
               go_to(3,20);
               prfmlt(PRSENT);
               usrptr->substt=number+WAITWHITE;
               if (ses->side) {
                    usrptr->substt=number+WAITBLACK;
               }
          }
     }
     else {
          if (margc != 2 && margc != 3) {
               prfmlt(FORMAT);
          }
          else {
               list_moves(number,atol(margv[1]));
          }
     }
}

void
toggle_ansi(void)                 /* ANSI: colors or not                   */
{
     load_player();
     if (!ses->player.ansi) {
          ses->player.ansi=1;
     }
     else {
          ses->player.ansi=0;
     }
     dfaUpdate(&ses->player);
     prfmlt(ANSI+ses->player.ansi);
}

void
leave_module(void)                /* X: leave                              */
{
     tell_all(CHSBL55,usaptr->userid);
     usrptr->flags&=~NOINJO;
#ifdef GCWINNT
     btupmt(usrnum,0);
#else
     BTUPMT(usrnum,0);
#endif
     prfmlt(EXIT1);
}

void
try_move(void)                    /* a move typed in the module            */
{
     if (usrptr->substt > FULLWHITE) {
          go_to(47,9);
     }
     dfaSetBlk(game_file);
     if (dfaAcqEQ(&game,&ses->game,0)) {
          if (game.status == PLAYING || game.status == WANTBLACK
           || game.status == WANTWHITE) {
               if (sameas(usaptr->userid,game.white)) {
                    if (game.turn == 0) {
                         move_piece(0);
                    }
                    else {
                         prfmlt(NOTTURN);
                    }
               }
               else if (sameas(usaptr->userid,game.black)) {
                    if (game.turn == 1) {
                         move_piece(1);
                    }
                    else {
                         prfmlt(NOTTURN);
                    }
               }
               else {
                    prfmlt(NOTPLAY);
               }
          }
          else {
               prfmlt(NOTPLAY);
          }
     }
     else if (status == OVER) {
          prfmlt(GOVER);
     }
     else {
          prfmlt(STARTED);
     }
}

void
do_talk(void)                     /* what the user typed is talk           */
{
     rstrin();
     tell_game(ses->game,usrnum,CHSBL46,usaptr->userid,margv[0]);
     tell_user(CHSBL23);
}

void
do_start(void)                    /* START in the module                   */
{
     if (usrptr->substt < FULLWHITE) {
          if (start_game() != 1) {
               return;
          }
          prfmlt(START1,game.number);
          ses->game=game.number;
          show_board();
          list_watchers(ses->game);
     }
     else {
          go_to(47,9);
          prfmlt(NOTSTR);
     }
}

void
restore_screen(void)              /* a list is done, draw the screen again */
{
     usrptr->substt=ses->game+FULLWHITE;
     if (ses->side) {
          usrptr->substt=ses->game+FULLBLACK;
     }
     show_screen(ses->game);
     go_to(0,20);
     prfmlt(BLACKBD);
     go_to(1,20);
     prfmlt(TALK);
     go_to(3,20);
}

void
set_rated(void)                   /* RATE ON or RATE OFF                   */
{
     int unrated;

     setmbk(messages);
     if (margc != 2) {
          tell_user(CHSBL24);
          return;
     }
     if (sameas(margv[1],rawmsg(CHSBL25))) {
          unrated=0;
     }
     else if (sameas(margv[1],rawmsg(CHSBL26))) {
          unrated=1;
     }
     else {
          tell_user(CHSBL24);
          return;
     }
     dfaSetBlk(game_file);
     if (dfaAcqEQ(&game,&ses->game,0)) {
          if (!game.moves) {
               if (sameas(usaptr->userid,game.white)
                || sameas(usaptr->userid,game.black)) {
                    game.unrated=unrated;
                    dfaUpdate(&game);
                    tell_game(ses->game,-1,(unrated ? CHSBL47 : CHSBL48));
                    clrmlt();
                    prfmlt(WHITEC);
               }
               else {
                    tell_user(CHSBL27);
               }
          }
          else {
               tell_user(CHSBL28);
          }
     }
}

void
show_games(void)                  /* SHOW: list games                      */
{
     stzcpy(ses->list_user,usaptr->userid,UIDSIZ);
#ifdef GCWINNT
     btupmt(usrnum,0);
#else
     BTUPMT(usrnum,0);
#endif
     ses->listing=OWNGAMES;
     rstrin();
     if (margc >= 2) {
          if (sameas(margv[1],"ALL")) {
               ses->listing=ALLGAMES;
          }
          else {
               ses->listing=USERGAMES;
               stzcpy(ses->list_user,margv[1],UIDSIZ);
          }
     }
     list_step();
}

void
do_yell(void)                     /* YELL: tell everyone                   */
{
     setmbk(messages);
     if (margc > 1) {
          rstrin();
          tell_all(CHSBL59,usaptr->userid,margv[1]);
          tell_user(CHSBL29);
     }
     else {
          tell_user(CHSBL30);
     }
     clrmlt();
}

int
next_game(                        /* find a game that waits for the user   */
#ifdef GCWINNT
SHORT client)
#else
int client)
#endif
{
     int i;
     int turn;
     int current;
#ifdef GCWINNT
     int number;
#endif

     current=(client ? 0 : ses->game);
     setmbk(messages);
     dfaSetBlk(game_file);
#ifdef GCWINNT
     for (turn=0 ; turn < 2 ; turn++) {
#else
     for (turn=0,i=0 ; turn < 2 ; turn++) {
#endif
          if (dfaAcqEQ(&game,usaptr->userid,turn+1)) {
               if (game.status == PLAYING && game.turn == turn
                && game.number != current) {
                    if (client) {
                         rsp2read(NULL,-1,spr("%hd",game.number),NULL);
                         return(0);
                    }
#ifdef GCWINNT
                    if (usrptr->state == chess_state) {
#else
                    if (usrptr->state != chess_state) {
                         return(game.number);
                    }
                    ses->game=game.number;
                    usrptr->substt-=current;
                    usrptr->substt+=ses->game;
                    list_watchers(ses->game);
                    ses->side=1;
                    if (turn == 0 || ses->rip) {
                         ses->side=0;
                    }
                    show_board();
                    return(game.number);
               }
               for (i=0 ; i < max_games ; i++) {
                    if (!dfaAcqNX(&game)) {
                         break;
                    }
                    if (game.status == PLAYING && game.turn == turn
                     && game.number != current) {
                         if (client) {
                              rsp2read(NULL,-1,spr("%hd",game.number),NULL);
                              return(0);
                         }
                         if (usrptr->state != chess_state) {
                              return(game.number);
                         }
#endif
                         ses->game=game.number;
                         usrptr->substt-=current;
                         usrptr->substt+=ses->game;
                         list_watchers(ses->game);
                         ses->side=1;
                         if (turn == 0 || ses->rip) {
                              ses->side=0;
                         }
                         show_board();
#ifdef GCWINNT
                    }
                    number=game.number;/* No effect                        */
                    return(game.number);
               }
               for (i=0 ; i < max_games ; i++) {
                    if (!dfaAcqNX(&game)) {
                         i=max_games;  /* No effect                        */
                         break;
                    }
                    if (game.status == PLAYING && game.turn == turn
                     && game.number != current) {
                         if (client) {
                              rsp2read(NULL,-1,spr("%hd",game.number),NULL);
                              return(0);
                         }
                         if (usrptr->state == chess_state) {
                              ses->game=game.number;
                              usrptr->substt-=current;
                              usrptr->substt+=ses->game;
                              list_watchers(ses->game);
                              ses->side=1;
                              if (turn == 0 || ses->rip) {
                                   ses->side=0;
                              }
                              show_board();
                         }
#endif
                         return(game.number);
                    }
               }
          }
     }
     if (client) {
          rejectreq();
     }
     else if (usrptr->state == chess_state) {
          tell_user(CHSBL31);
     }
     return(0);
}

void
resign_game(                      /* RESIGN: give a game up                */
#ifdef GCWINNT
SHORT number,
SHORT client)
#else
int number,
int client)
#endif
{
     char key[KEYLEN];
     struct player record;

     setmbk(messages);
     dfaSetBlk(game_file);
     if (!dfaAcqEQ(&game,&number,0) && client) {
          rejectreq();
          return;
     }
     if (!sameas(usaptr->userid,game.white)
      && !sameas(usaptr->userid,game.black)) {
          if (client) {
               rejectreq();
          }
          else {
               tell_user(CHSBL32);
          }
          return;
     }
     if (game.moves >= min_moves && game.status == PLAYING) {
          memset(&record,0,sizeof(struct player));
          if (sameas(usaptr->userid,game.white)) {
               stlcpy(game.last_move,rawmsg(CHSBL52),MOVELEN);
               game.moves++;
               game.status=OVER;
               dfaUpdate(&game);
               count_result(game.black,game.white,0);
               tell_game(ses->game,usrnum,CHSBL49,game.white,game.black);
               dfaSetBlk(move_file);
               sprintf(key,"%03hd%04hd",game.number,game.moves+1);
               stzcpy(move.key,key,KEYLEN);
               stzcpy(move.white,rawmsg(CHSBL50),WORDLEN);
               stzcpy(move.black,rawmsg(CHSBL51),WORDLEN);
               move.number=game.moves;
               move.game=game.number;
               if (!dfaInsertDup(&move)) {
                    sprintf(key,"%03hd%04hd",game.number,game.moves+2);
                    stzcpy(move.key,key,KEYLEN);
                    dfaInsertDup(&move);
               }
          }
          else {
               stlcpy(game.last_move,rawmsg(CHSBL52),MOVELEN);
               game.status=OVER;
               game.moves++;
               dfaUpdate(&game);
               count_result(game.white,game.black,0);
               tell_game(ses->game,usrnum,CHSBL49,game.black,game.white);
               dfaSetBlk(move_file);
               sprintf(key,"%03hd%04hd",game.number,game.moves+1);
               stzcpy(move.key,key,KEYLEN);
               stzcpy(move.black,rawmsg(CHSBL50),WORDLEN);
               stzcpy(move.white,rawmsg(CHSBL51),WORDLEN);
               move.number=game.moves;
               move.game=game.number;
               if (!dfaInsertDup(&move)) {
                    sprintf(key,"%03hd%04hd",game.number,game.moves+2);
                    stzcpy(move.key,key,KEYLEN);
                    dfaInsertDup(&move);
               }
          }
          game.status=OVER;
          dfaSetBlk(game_file);
          dfaUpdate(&game);
          go_to(0,20);
          prfmlt(BLACKBD);
          go_to(1,20);
          prfmlt(TALK);
          go_to(3,20);
          send_white(ses->game,0);
          send_waiting(ses->game);
          if (client) {
               update_clients(game.number);
          }
          else {
               tell_user(CHSBL33);
          }
     }
     else if (!client) {
          if (game.status == OVER) {
               tell_user(CHSBL34);
          }
          else {
               tell_user(CHSBL35,min_moves);
          }
     }
     if (client) {
          rejectreq();
     }
}

void
rip_move(                         /* draw a move on the RIP board          */
int fromcol,
int fromrow,
int tocol,
int torow,
int piece)
{
     draw_square(fromcol,fromrow,EMPTY);
     draw_square(tocol,torow,piece);
     prfmlt(RIPEND);
}

void
show_move(                        /* draw a move for who watches           */
int fromcol,
int fromrow,
int tocol,
int torow,
int piece)
{
     rip_move(fromcol,fromrow,tocol,torow,piece);
     send_board(1,ses->game,2);
     draw_white(fromcol,fromrow,tocol,torow,piece);
     send_white(ses->game,0);
     draw_black(fromcol,fromrow,tocol,torow,piece);
     send_black(ses->game,0);
}

void
send_board(                       /* show the board to who watches it      */
#ifdef GCWINNT
SHORT ansi,                       /*   1 = users with ANSI, 0 = without    */
SHORT number,
#else
int ansi,                         /*   1 = users with ANSI, 0 = without    */
int number,
#endif
int who)                          /*   0 = from White, 1 = Black, 2 = RIP  */
{
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
          if (othusp->state == chess_state && othusp->substt < FULLWHITE
           && oth->game == number && oth->player.ansi == ansi
           && !(othusp->flags&ISGCSU)) {
               switch (who) {
               case 0:
                    if (oth->side == 0) {
                         outmlt(othusn);
                    }
                    break;
               case 1:
                    if (oth->side) {
                         outmlt(othusn);
                    }
                    break;
               case 2:
                    if (oth->side == 0 && oth->rip) {
                         outmlt(othusn);
                    }
                    break;
               }
          }
     }
     clrmlt();
}

void
list_step(void)                   /* show the next game of a long list     */
{
     setmbk(messages);
     dfaSetBlk(game_file);
     if (ses->flags&LISTING) {
#ifdef GCWINNT
          if (btuoba(usrnum) >= 100) {
               dfaGetAbs(&game,ses->position,0);
               list_game();
               if (dfaQueryNX()) {
                    ses->position=dfaAbs();
               }
               else {
                    end_listing();
                    return;
               }
#else
          if (BTUOBA(usrnum) < 100) {
               BTUINJ(usrnum,CYCLE);
               return;
#endif
          }
#ifdef GCWINNT
          btuinj(usrnum,CYCLE);
#else
          dfaGetAbs(&game,ses->position,0);
          list_game();
          if (dfaQueryNX()) {
               ses->position=dfaAbs();
               BTUINJ(usrnum,CYCLE);
               return;
          }
#endif
     }
     else {
          ses->position=0;
          ses->listed=0;
          ses->flags|=LISTING;
          if (dfaQueryLO(0)) {
               ses->position=dfaAbs();
#ifdef GCWINNT
               btuinj(usrnum,CYCLE);
          }
          else {
               end_listing();
#else
               BTUINJ(usrnum,CYCLE);
               return;
#endif
          }
     }
#ifndef GCWINNT
     end_listing();
#endif
}

void
list_game(void)                   /* list the game in memory, if it fits   */
{
     char names[2][UIDSIZ];
     char note[UIDSIZ];

     setmbk(messages);
     if (!ses->listed) {
          prfmlt(RIPHDR);
          if (ses->listing == ALLGAMES) {
               prfmlt(NEEDC);
          }
          if (ses->listing == OWNGAMES) {
               prfmlt(NEEDA);
          }
          if (ses->listing == USERGAMES) {
               prfmlt(NEEDB,ses->list_user);
          }
          ses->listed=1;
          prfmlt(NEEDS1);
          outmlt(usrnum);
          clrmlt();
     }
     if ((ses->listing == ALLGAMES && game.status)
      || sameas(ses->list_user,game.white)
      || sameas(ses->list_user,game.black)
      || (ses->listing == OWNGAMES && game.status
       && game.status != PLAYING)) {
          strcpy(names[0],game.white);
          strcpy(names[1],game.black);
          note[0]='\0';
          if (ses->listing == OWNGAMES
           && ((game.turn == 0 && sameas(ses->list_user,game.white))
            || (game.turn == 1 && sameas(ses->list_user,game.black)))) {
               strcpy(note,getMsgBlk(PROMPT1));
          }
          switch (game.status) {
          case WANTBLACK:
          case WANTWHITE:
               strcpy(note,getMsgBlk(PROMPT2));
               break;
          case OVER:
               strcpy(note,getMsgBlk(PROMPT3));
               break;
          }
          prfmlt(NEEDS2,game.number,game.white,game.black,names[game.turn],
                 game.moves);
          prfmlt(PCNTSR,note);
          outmlt(usrnum);
          clrmlt();
     }
}

void
list_games(                       /* list games, sorted by number          */
int which)                        /*   0 = of list_user, 1 = that wait for */
{                                 /*   the user, 2 = he can join           */
     int i;
     int j;
     int count;
     int swap;
     int number;
#ifdef GCWINNT
     SHORT found[MAXFOUND];
#else
     int found[MAXFOUND];
#endif

     setmbk(messages);
     dfaSetBlk(game_file);
     for (i=0 ; i < MAXFOUND ; i++) {
          found[i]=0;
     }
     count=0;
     switch (which) {
     case 0:
          for (j=0 ; j < 2 ; j++) {
               if (dfaAcqEQ(&game,ses->list_user,j+1)) {
                    found[count]=game.number;
                    count++;
                    for (i=0 ; i < max_games ; i++) {
                         if (!dfaAcqNX(&game)) {
                              break;
                         }
                         found[count]=game.number;
                         count++;
                    }
               }
          }
          break;
     case 1:
          for (j=0 ; j < 2 ; j++) {
               if (dfaAcqEQ(&game,usaptr->userid,j+1)) {
                    if (((game.turn == 0 && sameas(usaptr->userid,game.white))
                      || (game.turn == 1 && sameas(usaptr->userid,game.black)))
                     && game.status == PLAYING) {
                         found[count]=game.number;
                         count++;
                    }
                    for (i=0 ; i < max_games ; i++) {
                         if (!dfaAcqNX(&game)) {
                              break;
                         }
                         if (((game.turn == 0
                            && sameas(usaptr->userid,game.white))
                           || (game.turn == 1
                            && sameas(usaptr->userid,game.black)))
                          && game.status == PLAYING) {
                              found[count]=game.number;
                              count++;
                         }
                    }
               }
          }
          break;
     case 2:
          number=1;
          if (dfaAcqEQ(&game,&number,3)) {
               if (!sameas(usaptr->userid,game.white)
                && !sameas(usaptr->userid,game.black)) {
                    found[count]=game.number;
                    count++;
               }
               for (i=0 ; i < max_games ; i++) {
                    if (!dfaAcqNX(&game)) {
                         break;
                    }
                    if (!sameas(usaptr->userid,game.white)
                     && !sameas(usaptr->userid,game.black)) {
                         found[count]=game.number;
                         count++;
                    }
               }
          }
          break;
     }
     for (i=0 ; i < count ; i++) {
          for (j=i ; j < count ; j++) {
               if (found[i] > found[j]) {
                    swap=found[i];
                    found[i]=found[j];
                    found[j]=swap;
               }
          }
     }
     number=0;
     for (i=0 ; i < count ; i++) {
          if (found[i] && found[i] != number) {
               number=found[i];
               switch (which) {
               case 0:
               case 1:
                    dfaAcqEQ(&game,&number,0);
                    break;
               case 2:
                    dfaAcqEQ(&game,&number,0);
                    stzcpy(ses->list_user,(game.status == WANTBLACK
                           ? game.black : game.white),UIDSIZ);
                    break;
               }
               list_game();
          }
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
has_turn(void)                    /* does a game wait for the user?        */
{
     int i;
     int turn;

     setmbk(messages);
     dfaSetBlk(game_file);
     for (turn=0 ; turn < 2 ; turn++) {
          if (dfaAcqEQ(&game,usaptr->userid,turn+1)) {
               if (((game.turn == 0 && sameas(usaptr->userid,game.white))
                 || (game.turn == 1 && sameas(usaptr->userid,game.black)))
                && game.status == PLAYING) {
                    return(1);
               }
               for (i=0 ; i < max_games ; i++) {
                    if (!dfaAcqNX(&game)) {
#ifdef GCWINNT
                         i=max_games;  /* No effect                        */
#endif
                         break;
                    }
                    if (((game.turn == 0 && sameas(usaptr->userid,game.white))
                      || (game.turn == 1 && sameas(usaptr->userid,game.black)))
                     && game.status == PLAYING) {
                         return(1);
                    }
               }
          }
     }
     return(0);
}

void
end_listing(void)                 /* a long list is done                   */
{
     ses->flags&=~LISTING;
     if (!ses->listed) {
          prfmlt(NOPEN);
     }
     if (usrptr->substt == LISTFIRST) {
          ses->listing=USERGAMES;
          setmbk(messages);
          prfmlt(ses->player.ansi ? ANSI1 : ANSI);
          prfmlt(ses->player.scroll ? SCROLL2 : SCROLL);
          list_present();
          prfmlt(WELCOME);
          usrptr->substt=LINEWHITE;
          outmlt(usrnum);
          if (!ses->rip) {
#ifdef GCWINNT
               btupmt(usrnum,':');
#else
               BTUPMT(usrnum,':');
#endif
          }
     }
     else {
          prfmlt(ENDING);
          prfmlt(RETURN);
          outmlt(usrnum);
          if (!ses->rip) {
#ifdef GCWINNT
               btupmt(usrnum,':');
#else
               BTUPMT(usrnum,':');
#endif
          }
     }
}

void
offer_draw(                       /* DRAW: offer a draw, or accept one     */
#ifdef GCWINNT
SHORT number,
SHORT client)
#else
int number,
int client)
#endif
{
     char key[KEYLEN];
     struct player record;

     setmbk(messages);
     dfaSetBlk(game_file);
     if (!dfaAcqEQ(&game,&number,0) && client) {
          rejectreq();
          return;
     }
     if (!sameas(usaptr->userid,game.white)
      && !sameas(usaptr->userid,game.black)) {
          if (client) {
               rejectreq();
          }
          else {
               tell_user(CHSBL36);
          }
          return;
     }
     if (game.status == PLAYING) {
          memset(&record,0,sizeof(struct player));
          if (sameas(usaptr->userid,game.white)) {
               if (game.draw == BLACKASKS) {
                    game.draw=AGREED;
                    game.moves++;
                    stlcpy(game.last_move,rawmsg(CHSBL39),MOVELEN);
                    dfaUpdate(&game);
                    count_result(game.white,game.black,1);
                    tell_game(ses->game,usrnum,CHSBL53,game.white,game.black);
                    dfaSetBlk(move_file);
                    sprintf(key,"%03hd%04hd",game.number,game.moves+1);
                    stzcpy(move.key,key,KEYLEN);
                    stzcpy(move.black,rawmsg(CHSBL40),WORDLEN);
                    stzcpy(move.white,rawmsg(CHSBL41),WORDLEN);
                    move.number=game.moves+1;
                    move.game=game.number;
                    dfaInsert(&move);
               }
               else {
                    if (game.draw == 0) {
                         game.draw=WHITEASKS;
                         if (!client) {
                              tell_user(CHSBL37);
                         }
                    }
                    else {
                         game.draw=0;
                         if (!client) {
                              tell_user(CHSBL38);
                         }
                    }
                    dfaUpdate(&game);
               }
          }
          else {
               if (game.draw == WHITEASKS) {
                    game.draw=AGREED;
                    game.moves++;
                    stlcpy(game.last_move,rawmsg(CHSBL39),MOVELEN);
                    dfaUpdate(&game);
                    count_result(game.white,game.black,1);
                    tell_game(ses->game,usrnum,CHSBL53,game.black,game.white);
                    dfaSetBlk(move_file);
                    sprintf(key,"%03hd%04hd",game.number,game.moves);
                    stzcpy(move.key,key,KEYLEN);
                    stzcpy(move.white,rawmsg(CHSBL40),WORDLEN);
                    stzcpy(move.black,rawmsg(CHSBL41),WORDLEN);
                    move.number=game.moves;
                    move.game=game.number;
                    dfaInsert(&move);
               }
               else {
                    if (game.draw == 0) {
                         game.draw=BLACKASKS;
                         if (!client) {
                              tell_user(CHSBL37);
                         }
                    }
                    else {
                         game.draw=0;
                         if (!client) {
                              tell_user(CHSBL38);
                         }
                    }
                    dfaUpdate(&game);
               }
          }
          if (client) {
               update_clients(game.number);
          }
          else if (game.draw == AGREED) {
               game.status=OVER;
               dfaSetBlk(game_file);
               dfaUpdate(&game);
               tell_game(ses->game,usrnum,CHSBL54);
               tell_user(CHSBL42);
          }
     }
     if (client) {
          rejectreq();
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_move(void)                     /* do margv[] hold a move, as "E2 E4"?   */
{
     int fromcol;
     int fromrow;
     int tocol;
     int torow;

     if (margc < 2 || strlen(margv[1]) != 2 || strlen(margv[0]) != 2) {
          return(0);
     }
     fromcol=tolower(margv[0][0])-'a';
     fromrow=abs(margv[0][1]-'8');
     tocol=tolower(margv[1][0])-'a';
     torow=abs(margv[1][1]-'8');
     return(fromcol >= 0 && fromcol <= 7 && fromrow >= 0 && fromrow <= 7
      && tocol >= 0 && tocol <= 7 && torow >= 0 && torow <= 7);
}

void
tell_opponent(                    /* tell the opponent, wherever he is     */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
char *userid,
char *text)
{
     struct player record;

     setmbk(messages);
     dfaSetBlk(player_file);
     if (onsys(userid)) {
          if ((othusp->flags&ISGCSU) && client_game[othusn] == number) {
               send_clients(number,text,-1,-1);
               return;
          }
          if (usroff(othusn)->state == chess_state) {
               if (oth->game != number) {
                    prfmlt(BPCNTSR,text);
               }
               else {
                    prfmlt(BEEP);
                    prfmlt(NOWTRN);
               }
               outmlt(othusn);
               return;
          }
          if (dfaAcqEQ(&record,userid,0) && record.announce
           && record.game != number) {
               prfmlt(BPCNTSR,text);
               injoth();
          }
     }
     clrmlt();
}

void
show_others(void)                 /* show the board to players elsewhere   */
{
     int ansi;
     struct player record;

     ansi=0;
     if (!(usaptr->flags&ISGCSU)) {   /* Original: usrptr is meant         */
          if (usaptr->ansifl&ANSON) {
               ansi=1;
          }
          setmbk(messages);
          if (sameas(usaptr->userid,game.white)) {
               if (usrptr->state != chess_state) {
                    draw_board(ansi,0);
                    outmlt(usrnum);
                    clrmlt();
               }
               if (onsys(game.black) && usroff(othusn)->state != chess_state) {
                    dfaSetBlk(player_file);
                    if (dfaAcqEQ(&record,game.black,0)
                     && record.game == game.number) {
                         ansi=0;
                         othuap=uacoff(othusn);
                         if (othuap->ansifl&ANSON) {
                              ansi=1;
                         }
                         draw_board(ansi,1);
                         injoth();
                    }
               }
          }
          else {
               if (usrptr->state != chess_state) {
                    draw_board(ansi,1);
                    outmlt(usrnum);
                    clrmlt();
               }
               if (onsys(game.white) && usroff(othusn)->state != chess_state
                && dfaAcqEQ(&record,game.white,0)) {
                    dfaSetBlk(player_file);
                    if (record.game == game.number) {
                         ansi=0;
                         othuap=uacoff(othusn);
                         if (othuap->ansifl&ANSON) {
                              ansi=1;
                         }
                         draw_board(ansi,0);
                         injoth();
                    }
               }
          }
          clrmlt();
     }
}

void
sysop_menu(void)                  /* MENU: the Sysop menu                  */
{
     usrptr->substt=SYSMENU;
     prfmlt(SYSOP1);
#ifdef GCWINNT
     btupmt(usrnum,0);
#else
     BTUPMT(usrnum,0);
#endif
}

void
show_player(void)                 /* the player that the Sysop edits       */
{
     setmbk(messages);
     dfaSetBlk(player_file);
     if (dfaAcqEQ(NULL,edited,0)) {
          dfaUpdate(&ses->player);
     }
     prfmlt(SYSOPA2A,ses->player.userid,
            spr("%4ld",ses->player.rating),ses->player.games,
            ses->player.wins,l2as(ses->player.lowest),
            ses->player.losses,option_text[(ses->player.announce ? 0 : 1)],
            ses->player.draws,option_text[(ses->player.ansi ? 0 : 1)],
            ses->player.finished,option_text[(ses->player.scroll ? 0 : 1)]);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
pawn_blocked(                     /* can this pawn not go there?           */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
     int cols;
     int rows;
#ifdef GCWINNT
     SHORT piece;
     SHORT blocked;
#else
     int piece;
     int blocked;
#endif

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
     cols=abs(fromcol-tocol);
     rows=abs(fromrow-torow);
     piece=game.board[tocol][torow];
     blocked=0;
     if (side == 0) {
          if (fromrow > torow) {
               if (cols == 0) {
#ifdef GCWINNT
                    if (rows == 2 && fromrow != 6) {
                         return(1);
                    }
                    if (rows > 2) {
                         return(1);
                    }
                    if (piece) {
                         return(1);
                    }
                    if (rows == 2 && game.board[fromcol][fromrow-1]) {
#else
                    if ((rows == 2 && fromrow != 6) || rows > 2 || piece
                     || (rows == 2 && game.board[fromcol][fromrow-1])) {
#endif
                         blocked=1;
                    }
               }
               else {
                    if (!(game.passed[1][0] == tocol
                      && game.passed[1][1] == torow) && piece < 7) {
                         blocked=1;
                    }
#ifdef GCWINNT
                    if (cols > 1) {
                         return(1);
                    }
                    if (rows != 1) {
#else
                    if (cols > 1 || rows != 1) {
#endif
                         blocked=1;
                    }
               }
          }
          else {
               blocked=1;
          }
     }
     else {
          if (fromrow < torow) {
               if (cols == 0) {
                    if (rows == 2 && fromrow != 1) {
                         blocked=1;
                    }
                    if (rows > 2) {
                         blocked=1;
                    }
                    if (piece) {
                         blocked=1;
                    }
                    if (rows == 2 && game.board[fromcol][fromrow+1]) {
                         blocked=1;
                    }
               }
               else {
                    if (!(game.passed[0][0] == tocol
                      && game.passed[0][1] == torow)
                     && (piece == 0 || piece > 7)) {
                         blocked=1;
                    }
#ifdef GCWINNT
                    if (cols > 1) {
                         return(1);
                    }
                    if (rows != 1) {
#else
                    if (cols > 1 || rows != 1) {
#endif
                         blocked=1;
                    }
               }
          }
          else {
               blocked=1;
          }
     }
     return(blocked);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
rook_blocked(                     /* can this rook not go there?           */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif
     int i;
     int j;
     int piece;

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
     piece=game.board[tocol][torow];
     blocked=0;
     if (fromcol == tocol && fromrow == torow) {
          blocked=1;
     }
#ifdef GCWINNT
     else if (fromcol == tocol || fromrow == torow) {
          if (fromcol == tocol) {
               if (piece == 0 || (piece > 10 && side == 0)
                || (piece < 10 && side == 1)) {
                    if (torow > fromrow) {
                         for (j=fromrow+1 ; j < torow ; j++) {
                              if (game.board[fromcol][j]) {
                                   blocked=1;
                              }
                         }
                    }
                    else {
                         for (j=torow+1 ; j < fromrow ; j++) {
                              if (game.board[fromcol][j]) {
                                   blocked=1;
                              }
#else
     else if (fromcol != tocol && fromrow != torow) {
          blocked=1;
     }
     else if (fromcol == tocol) {
          if (piece == 0 || (piece > 10 && side == 0)
           || (piece < 10 && side == 1)) {
               if (torow > fromrow) {
                    for (j=fromrow+1 ; j < torow ; j++) {
                         if (game.board[fromcol][j]) {
                              blocked=1;
#endif
                         }
                    }
               }
               else {
#ifdef GCWINNT
                    blocked=1;
#else
                    for (j=torow+1 ; j < fromrow ; j++) {
                         if (game.board[fromcol][j]) {
                              blocked=1;
                         }
                    }
#endif
               }
          }
          else {
#ifdef GCWINNT
               if (piece == 0 || (piece > 10 && side == 0)
                || (piece < 10 && side == 1)) {
                    if (tocol > fromcol) {
                         for (i=fromcol+1 ; i < tocol ; i++) {
                              if (game.board[i][fromrow]) {
                                   blocked=1;
                              }
                         }
                    }
                    else {
                         for (i=tocol+1 ; i < fromcol ; i++) {
                              if (game.board[i][fromrow]) {
                                   blocked=1;
                              }
#else
               blocked=1;
          }
     }
     else {
          if (piece == 0 || (piece > 10 && side == 0)
           || (piece < 10 && side == 1)) {
               if (tocol > fromcol) {
                    for (i=fromcol+1 ; i < tocol ; i++) {
                         if (game.board[i][fromrow]) {
                              blocked=1;
#endif
                         }
                    }
               }
               else {
#ifdef GCWINNT
                    blocked=1;
#else
                    for (i=tocol+1 ; i < fromcol ; i++) {
                         if (game.board[i][fromrow]) {
                              blocked=1;
                         }
                    }
#endif
               }
          }
#ifdef GCWINNT
     }
     else {
          blocked=1;
#else
          else {
               blocked=1;
          }
#endif
     }
     return(blocked);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
knight_blocked(                   /* can this knight not go there?         */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
     int cols;
     int rows;
     int piece;
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
     cols=abs(fromcol-tocol);
     rows=abs(fromrow-torow);
     piece=game.board[tocol][torow];
     blocked=0;
     if ((piece > 10 && side == 1)
      || (piece > 0 && piece < 10 && side == 0)) {
          blocked=1;
     }
     if ((cols == 2 && rows != 1) || (rows == 2 && cols != 1)) {
          blocked=1;
     }
     if ((cols == 1 && rows != 2) || (rows == 1 && cols != 2)) {
          blocked=1;
     }
     if (cols > 2 || rows > 2) {
          blocked=1;
     }
     return(blocked);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
bishop_blocked(                   /* can this bishop not go there?         */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif
     int i;
     int cols;
     int rows;
     int col;
     int row;
     int piece;

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
     cols=abs(fromcol-tocol);
     rows=abs(fromrow-torow);
     piece=game.board[tocol][torow];
     blocked=0;
     if ((piece > 10 && side == 1)
      || (piece > 0 && piece < 10 && side == 0)) {
          blocked=1;
     }
     if (cols != rows || cols == 0) {
          blocked=1;
     }
     col=fromcol;
     row=fromrow;
     for (i=1 ; i < cols ; i++) {
          if (fromcol < tocol) {
               col++;
          }
          else {
               col--;
          }
          if (fromrow < torow) {
               row++;
          }
          else {
               row--;
          }
          if (game.board[col][row]) {
               blocked=1;
          }
     }
     return(blocked);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
queen_blocked(                    /* can this queen not go there?          */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
     int cols;
     int rows;
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
     cols=abs(fromcol-tocol);
     rows=abs(fromrow-torow);
     if (cols == rows) {
          blocked=bishop_blocked(side,fromcol,fromrow,tocol,torow);
     }
     else if ((cols == 0 && rows) || (rows == 0 && cols)) {
          blocked=rook_blocked(side,fromcol,fromrow,tocol,torow);
     }
     else {
          blocked=1;
     }
     return(blocked);
}

int
is_attacked(                      /* can the opponent reach this square?   */
int side,
int col,
int row)
{
     int i;
     int j;
     int piece;

     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               piece=game.board[i][j];
               if (!cannot_reach(piece,side,i,j,col,row)) {
                    return(1);
               }
          }
     }
     return(0);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
king_blocked(                     /* can this king not go there?           */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
     int cols;
     int rows;
     int piece;
#ifdef GCWINNT
     SHORT blocked;
#else
     int step;
     int blocked;
#endif

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
#ifdef GCWINNT
     cols=abs(fromcol-tocol);
#else
     cols=abs(step=fromcol-tocol);
#endif
     rows=abs(fromrow-torow);
     piece=game.board[tocol][torow];
#ifdef GCWINNT
     if (rows == 0 && ((fromcol-tocol == -2 && !game.castled[side][1])
       || (fromcol-tocol == 2 && !game.castled[side][0]))) {
#else
     if (rows == 0 && ((step == -2 && !game.castled[side][1])
       || (step == 2 && !game.castled[side][0]))) {
#endif
          if (side == 0) {
#ifdef GCWINNT
               if (fromcol-tocol == -2 && tocol == 6) {
#else
               if (step == -2 && tocol == 6) {
#endif
                    if (!game.board[5][7] && !game.board[6][7]
                     && game.board[7][7] == WROOK && !is_attacked(side,5,7)) {
                         return(0);
                    }
               }
#ifdef GCWINNT
               else if (fromcol-tocol == 2 && tocol == 2) {
#else
               else if (step == 2 && tocol == 2) {
#endif
                    if (!game.board[3][7] && !game.board[2][7]
                     && !game.board[1][7] && game.board[0][7] == WROOK
                     && !is_attacked(side,3,7)) {
                         return(0);
                    }
               }
          }
          else {
#ifdef GCWINNT
               if (fromcol-tocol == -2 && tocol == 6) {
#else
               if (step == -2 && tocol == 6) {
#endif
                    if (!game.board[5][0] && !game.board[6][0]
                     && game.board[7][0] == BROOK && !is_attacked(side,5,0)) {
                         return(0);
                    }
               }
#ifdef GCWINNT
               else if (fromcol-tocol == 2 && tocol == 2) {
#else
               else if (step == 2 && tocol == 2) {
#endif
                    if (!game.board[3][0] && !game.board[2][0]
                     && !game.board[1][0] && game.board[0][0] == BROOK
                     && !is_attacked(side,3,0)) {
                         return(0);
                    }
               }
          }
     }
     blocked=0;
     if (cols > 1 || rows > 1) {
          blocked=1;
     }
     if (side == 0 && piece < 7 && piece) {
          blocked=1;
     }
     if (side == 1 && piece > 7) {
          blocked=1;
     }
     return(blocked);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_check(                         /* is there a check after this move?     */
int fromcol,
int fromrow,
int tocol,
int torow,
int side,
int castle,                       /*   0 = no, 1 = long side, 2 = short    */
#ifdef GCWINNT
SHORT own)                        /*   1 = of the player who moves         */
#else
int own)                          /*   1 = of the player who moves         */
#endif
{
     int i;
     int j;
#ifdef GCWINNT
     SHORT check;
#else
     int check;
#endif
     int blackrow;
     int blackcol;
     int whiterow;
     int whitecol;
     int saved[8][8];
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif

     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               saved[i][j]=game.board[i][j];
          }
     }
     if (own) {
          if (game.board[fromcol][fromrow] == WPAWN && torow == 0) {
               game.board[fromcol][fromrow]=(side ? BQUEEN : WQUEEN);
          }
          game.board[tocol][torow]=game.board[fromcol][fromrow];
          game.board[fromcol][fromrow]=EMPTY;
     }
     else if (tocol != fromcol || torow != fromrow) {
          if ((side == 0 && game.board[fromcol][fromrow] == WPAWN
            && torow == 0)
           || (side && game.board[fromcol][fromrow] == BPAWN
            && torow == 7)) {
               if (sameto(margv[2],option_text[2])) {
                    game.board[tocol][torow]=(side ? BQUEEN : WQUEEN);
               }
               else {
                    game.board[tocol][torow]=(side ? BKNIGHT : WKNIGHT);
               }
          }
          else {
               game.board[tocol][torow]=game.board[fromcol][fromrow];
          }
          game.board[fromcol][fromrow]=EMPTY;
     }
     switch (castle) {
     case 2:
          game.board[5][(side ? 0 : 7)]=(side ? BROOK : WROOK);
          game.board[7][(side ? 0 : 7)]=EMPTY;
          break;
     case 1:
          game.board[3][(side ? 0 : 7)]=(side ? BROOK : WROOK);
          game.board[0][(side ? 0 : 7)]=EMPTY;
          break;
     }
#ifdef GCWINNT
     blocked=1;                   /* No effect                             */
#endif
     check=0;
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               switch (game.board[i][j]) {
               case WKING:
                    whitecol=i;
                    whiterow=j;
                    break;
               case BKING:
                    blackcol=i;
                    blackrow=j;
                    break;
               }
          }
     }
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               if ((side && !own) || (!side && own)) {
                    switch (game.board[i][j]) {
                    case BPAWN:
                         blocked=pawn_blocked(1,i,j,whitecol,whiterow);
                         break;
                    case BROOK:
                         blocked=rook_blocked(1,i,j,whitecol,whiterow);
                         break;
                    case BKNIGHT:
                         blocked=knight_blocked(1,i,j,whitecol,whiterow);
                         break;
                    case BBISHOP:
                         blocked=bishop_blocked(1,i,j,whitecol,whiterow);
                         break;
                    case BQUEEN:
                         blocked=queen_blocked(1,i,j,whitecol,whiterow);
                         break;
                    case BKING:
                         blocked=king_blocked(1,i,j,whitecol,whiterow);
                         break;
                    default:
                         blocked=1;
                         break;
                    }
               }
               else {
                    switch (game.board[i][j]) {
                    case WPAWN:
                         blocked=pawn_blocked(0,i,j,blackcol,blackrow);
                         break;
                    case WROOK:
                         blocked=rook_blocked(0,i,j,blackcol,blackrow);
                         break;
                    case WKNIGHT:
                         blocked=knight_blocked(0,i,j,blackcol,blackrow);
                         break;
                    case WBISHOP:
                         blocked=bishop_blocked(0,i,j,blackcol,blackrow);
                         break;
                    case WQUEEN:
                         blocked=queen_blocked(0,i,j,blackcol,blackrow);
                         break;
                    case WKING:
                         blocked=king_blocked(0,i,j,blackcol,blackrow);
                         break;
                    default:
                         blocked=1;
                         break;
                    }
               }
               if (!blocked) {
                    check=1;
               }
          }
     }
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               game.board[i][j]=saved[i][j];
          }
     }
     return(check);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
no_moves(                         /* can the opponent of side not move?    */
int side)
{
     int i;
     int j;

     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               if (game.board[i][j] < 10 && side == 1 && game.board[i][j]) {
                    if (!is_stuck(side,game.board[i][j],i,j)) {
                         return(0);
                    }
               }
               else if (game.board[i][j] > 10 && side == 0) {
                    if (!is_stuck(side,game.board[i][j],i,j)) {
                         return(0);
                    }
               }
          }
     }
     return(1);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_stuck(                         /* has this piece no move out of check?  */
int side,
int piece,
int col,
int row)
{
     int i;
     int j;
     int k;
     int m;
     int taken;
     int saved[8][8];

     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               saved[i][j]=game.board[i][j];
          }
     }
#ifdef GCWINNT
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
#else
     for (i=0,k=0 ; i < 8 ; i++) {
          for (j=0,k=0 ; j < 8 ; j++) {
#endif
               if ((i != col || j != row)
                && !cannot_reach(piece,side,col,row,i,j)) {
                    game.board[col][row]=EMPTY;
                    taken=game.board[i][j];
                    game.board[i][j]=piece;
                    if (!is_check(0,0,0,0,side,0,0)) {
                         for (k=0 ; k < 8 ; k++) {
                              for (m=0 ; m < 8 ; m++) {
                                   game.board[k][m]=saved[k][m];
                              }
                         }
                         return(0);
                    }
                    game.board[col][row]=piece;
                    game.board[i][j]=taken;
               }
          }
     }
     return(1);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
cannot_reach(                     /* can this piece not go there?          */
int piece,
int side,                         /*   0 = black pieces, 1 = white ones,   */
int fromcol,                      /*   the reverse of all others          */
int fromrow,
int tocol,
int torow)
{
     side=(side ? 0 : 1);
     switch (piece) {
     case WPAWN:
     case BPAWN:
          if ((side == 0 && piece == WPAWN)
           || (side == 1 && piece == BPAWN)) {
               return(pawn_blocked(side,fromcol,fromrow,tocol,torow));
          }
          break;
     case WROOK:
     case BROOK:
          if ((side == 0 && piece == WROOK)
           || (side == 1 && piece == BROOK)) {
               return(rook_blocked(side,fromcol,fromrow,tocol,torow));
          }
          break;
     case WKNIGHT:
     case BKNIGHT:
          if ((side == 0 && piece == WKNIGHT)
           || (side == 1 && piece == BKNIGHT)) {
               return(knight_blocked(side,fromcol,fromrow,tocol,torow));
          }
          break;
     case WBISHOP:
     case BBISHOP:
          if ((side == 0 && piece == WBISHOP)
           || (side == 1 && piece == BBISHOP)) {
               return(bishop_blocked(side,fromcol,fromrow,tocol,torow));
          }
          break;
     case WQUEEN:
     case BQUEEN:
          if ((side == 0 && piece == WQUEEN)
           || (side == 1 && piece == BQUEEN)) {
               return(queen_blocked(side,fromcol,fromrow,tocol,torow));
          }
          break;
     case WKING:
     case BKING:
          if ((side == 0 && piece == WKING)
           || (side == 1 && piece == BKING)) {
               return(king_away(side,fromcol,fromrow,tocol,torow));
          }
          break;
     }
     return(1);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
king_away(                        /* king_blocked() without castling       */
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
     int cols;
     int rows;
     int piece;
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif

     if (tocol < 0 || tocol > 7 || torow < 0 || torow > 7) {
          return(1);
     }
     cols=abs(fromcol-tocol);
     rows=abs(fromrow-torow);
     piece=game.board[tocol][torow];
     blocked=0;
     if (cols > 1 || rows > 1) {
          blocked=1;
     }
     if (side == 0 && piece < 7 && piece) {
          blocked=1;
     }
     if (side == 1 && piece > 7) {
          blocked=1;
     }
     return(blocked);
}

void
show_valid(                       /* VALID: the moves of who is to play    */
#ifdef GCWINNT
SHORT number,
SHORT client)
#else
int number,
int client)
#endif
{
#ifdef GCWINNT
     SHORT found;
#else
     int found;
#endif
     int i;
     int j;
     int side;

     found=0;
     if (client) {
          rsptmp[0]='\0';
     }
     else {
          prfmlt(VALIDM);
          outmlt(usrnum);
          dfaSetBlk(game_file);
          if (!dfaAcqEQ(&game,&number,0)) {
               prfmlt(ENDING);
               return;
          }
     }
     side=game.turn;
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               if (game.board[i][j] < 10 && side == 0
                && game.board[i][j]) {
                    show_piece(i,j,game.board[i][j]);
                    if (show_piece_moves(side,game.board[i][j],i,j,
                                         client)) {
                         if (client) {
                              stp4cs(prfbuf);
                              sprintf(&rsptmp[strlen(rsptmp)],"%s%s",
                                      (found ? "\t" : ""),prfbuf);
                              found=1;
                         }
                         else {
                              prfmlt(DONVAL);
                              outmlt(usrnum);
                         }
                    }
                    clrmlt();
               }
               else if (game.board[i][j] > 10 && side == 1) {
                    show_piece(i,j,game.board[i][j]);
                    if (show_piece_moves(side,game.board[i][j],i,j,
                                         client)) {
                         if (client) {
                              stp4cs(prfbuf);
                              sprintf(&rsptmp[strlen(rsptmp)],"%s%s",
                                      (found ? "\t" : ""),prfbuf);
                              found=1;
                         }
                         else {
                              prfmlt(DONVAL);
                              outmlt(usrnum);
                         }
                    }
                    clrmlt();
               }
          }
     }
     prfmlt(ENDING);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
show_piece_moves(                 /* list where a piece can go             */
int side,
int piece,
int col,
int row,
#ifdef GCWINNT
SHORT client)
#else
int client)
#endif
{
     int i;
     int j;
     int taken;
#ifdef GCWINNT
     SHORT found;
#else
     int found;
#endif

     found=0;
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               if ((i != col || j != row)
                && !is_blocked(piece,side,col,row,i,j)) {
                    game.board[col][row]=EMPTY;
                    taken=game.board[i][j];
                    game.board[i][j]=piece;
                    if (!is_check(0,0,0,0,abs(side-1),0,0)) {
                         found=1;
                         prfmlt(VLDMOV,i+'A',abs(j-8));
                         if (!client) {
                              outmlt(usrnum);
                              clrmlt();
                         }
                    }
                    game.board[col][row]=piece;
                    game.board[i][j]=taken;
               }
          }
     }
     return(found);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_blocked(                       /* can this piece not go there?          */
int piece,
int side,
int fromcol,
int fromrow,
int tocol,
int torow)
{
#ifdef GCWINNT
     SHORT blocked;
#else
     int blocked;
#endif

     switch (piece) {
     case WPAWN:
     case BPAWN:
          return(pawn_blocked(side,fromcol,fromrow,tocol,torow));
     case WROOK:
     case BROOK:
          return(rook_blocked(side,fromcol,fromrow,tocol,torow));
     case WKNIGHT:
     case BKNIGHT:
          return(knight_blocked(side,fromcol,fromrow,tocol,torow));
     case WBISHOP:
     case BBISHOP:
          return(bishop_blocked(side,fromcol,fromrow,tocol,torow));
     case WQUEEN:
     case BQUEEN:
          return(queen_blocked(side,fromcol,fromrow,tocol,torow));
     case WKING:
     case BKING:
          blocked=king_blocked(side,fromcol,fromrow,tocol,torow);
          if (!blocked && abs(tocol-fromcol) > 1 && game.check[side]) {
               return(1);
          }
          return(blocked);
     }
     return(1);
}

void
show_piece(                       /* name a piece and its square           */
int col,
int row,
int piece)
{
     char letter;

     switch (piece) {
     case WPAWN:
     case BPAWN:
          letter='P';
          break;
     case WROOK:
     case BROOK:
          letter='R';
          break;
     case WKNIGHT:
     case BKNIGHT:
          letter='N';
          break;
     case WBISHOP:
     case BBISHOP:
          letter='B';
          break;
     case WQUEEN:
     case BQUEEN:
          letter='Q';
          break;
     case WKING:
     case BKING:
          letter='K';
          break;
     }
     prfmlt(WHATEVER,letter,col+'A',abs(row-8));
}

#include "license.h"

char *
rip_number(                       /* a number in RIP's base 36, two digits */
int value)
{
     int high;
     int low;

     high=value/36;
     low=value-high*36;
     rip_digits[0]=(high < 10 ? high+'0' : high-10+'A');
     rip_digits[1]=(low < 10 ? low+'0' : low-10+'A');
     rip_digits[2]='\0';
     return(rip_digits);
}

void
enter_move(void)                  /* MOVE: start to enter a move by mouse  */
{
     dfaSetBlk(game_file);
#ifdef GCWINNT
     if (dfaAcqEQ(&game,&ses->game,0)) {
          if ((!game.turn && sameas(usaptr->userid,game.white))
           || (game.turn == 1 && sameas(usaptr->userid,game.black))) {
               ses->entering=1;
               memset(ses->squares,0,sizeof(ses->squares));
               prfmlt(CHESMOVE);
          }
          else {
               prfmlt(NOTTURN);
          }
#else
     if (dfaAcqEQ(&game,&ses->game,0)
      && ((!game.turn && sameas(usaptr->userid,game.white))
       || (game.turn == 1 && sameas(usaptr->userid,game.black)))) {
          ses->entering=1;
          memset(ses->squares,0,sizeof(ses->squares));
          prfmlt(CHESMOVE);
#endif
     }
     else {
          prfmlt(NOTTURN);
     }
}

void
draw_square(                      /* draw a square of the RIP board        */
int col,
int row,
int piece)
{
     char x[10];
     char y[10];
     char *icon;

     icon=NULL;
     strcpy(x,rip_number(col*50+10));
     strcpy(y,rip_number(row*32+8));
     switch (piece) {
     case EMPTY:
          icon="chesspc.icn";
          break;
     case WPAWN:
          icon="wpawn.icn";
          break;
     case WROOK:
          icon="wrook.icn";
          break;
     case WKNIGHT:
          icon="whorse.icn";
          break;
     case WBISHOP:
          icon="wbishop.icn";
          break;
     case WQUEEN:
          icon="wqueen.icn";
          break;
     case WKING:
          icon="wking.icn";
          break;
     case BPAWN:
          icon="bpawn.icn";
          break;
     case BROOK:
          icon="brook.icn";
          break;
     case BKNIGHT:
          icon="bhorse.icn";
          break;
     case BBISHOP:
          icon="bbishop.icn";
          break;
     case BQUEEN:
          icon="bqueen.icn";
          break;
     case BKING:
          icon="bking.icn";
          break;
     }
     if (icon) {
          prfmlt(RIPPPEC,x,y,icon);
     }
     if ((col%2 == 0 && row%2) || (col%2 && row%2 == 0)) {
          strcpy(x,rip_number(col*50+11));
          strcpy(y,rip_number(row*32+9));
          prfmlt(FILLBLUE,x,y);
     }
}

void
mark_square(void)                 /* mark the chosen square                */
{
     int col;
     int row;
     char x[10];
     char y[10];

     col=ses->squares[0]-'A';
     row=8-(ses->squares[1]-'0');
     strcpy(x,rip_number(col*50+11));
     strcpy(y,rip_number(row*32+9));
     prfmlt(FILLYELL,x,y);
     outmlt(usrnum);
     clrmlt();
}

void
unmark_square(void)               /* give the chosen square its color back */
{
     int col;
     int row;
     char x[10];
     char y[10];

     col=ses->squares[0]-'A';
     row=8-(ses->squares[1]-'0');
     strcpy(x,rip_number(col*50+11));
     strcpy(y,rip_number(row*32+9));
     prfmlt((col%2 == 0 && row%2 == 0) || (col%2 && row%2)
            ? FILLMAGN : FILLBLUE,x,y);
}

void
rip_list(void)                    /* the RIP button for the last moves     */
{
     int first;

     dfaSetBlk(game_file);
     if (dfaAcqEQ(&game,&ses->game,0)) {
          first=game.moves-10;
          if (first < 1) {
               first=1;
          }
          sprintf(input,"LIST %d",first);
          inplen=strlen(input);
          parsin();
          do_list(ses->game);
     }
}

void
do_rip_move(void)                 /* make the move entered by mouse        */
{
     strcpy(input,ses->squares);
     inplen=strlen(input);
     parsin();
     try_move();
     ses->entering=0;
}

void
end_rip_move(void)                /* ask for the piece of a promotion      */
{
     int col;
     int row;
     int torow;
     int piece;

     strcpy(input,ses->squares);
     inplen=strlen(input);
     parsin();
     col=tolower(margv[0][0])-'a';
     row=abs(margv[0][1]-'8');
     torow=abs(margv[1][1]-'8');
     dfaSetBlk(game_file);
     if (dfaAcqEQ(&game,&ses->game,0)) {
          piece=game.board[col][row];
          if ((piece == WPAWN || piece == BPAWN)
           && (torow == 0 || torow == 7)) {
               prfmlt(PROMOTE);
               return;
          }
     }
     do_rip_move();
}

void
client_data(                      /* "gamdat": all about a game            */
char *name)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     if (margc != 2 || !read_game(number=atol(margv[1]))) {
          rejectreq();
          return;
     }
     convert_game(number);
     rsp2read(NULL,sizeof(struct clgame),client_record,game_fda);
}

void
convert_game(                     /* put a game in client_record           */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     int i;
     int j;

     dfaSetBlk(game_file);
     if (game.number == number || read_game(number)) {
          memset(client_record,0,sizeof(struct clgame));
          client_record->number=game.number;
          c2bcpy(client_record->white,game.white,CLUIDSIZ);
          client_record->white_castled[0]=game.castled[0][0];
          client_record->white_castled[1]=game.castled[0][1];
          client_record->white_check=(game.check[0] ? -1 : 0);
          c2bcpy(client_record->black,game.black,CLUIDSIZ);
          client_record->black_castled[0]=game.castled[1][0];
          client_record->black_castled[1]=game.castled[1][1];
          client_record->black_check=(game.check[1] ? -1 : 0);
          c2bcpy(client_record->begun,game.begun,8);
          c2bcpy(client_record->last_date,game.last_date,8);
          c2bcpy(client_record->last_time,game.last_time,8);
          for (i=0 ; i < 8 ; i++) {
               for (j=0 ; j < 8 ; j++) {
                    client_record->board[j][i]=game.board[i][j];
               }
          }
          client_record->turn=game.turn;
          client_record->moves=game.moves;
          c2bcpy(client_record->last_move,game.last_move,7);
          client_record->unrated=game.unrated;
          client_record->draw=game.draw;
          if (game.status == OVER) {
               client_record->over=-1;
          }
          if (game.moves >= min_moves) {
               client_record->may_end=-1;
          }
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
read_game(                        /* read a game into game                 */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     if (dfaQueryEQ(&number,0)) {
          dfaAbsRec(&game,0);
          return(1);
     }
     else {
          return(0);
     }
}

void
client_list(                      /* "gamlst": one line per game           */
char *name,
int direction)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     if (direction < 0) {
          rejectreq();
          return;
     }
     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     if (margc == 1) {
#ifdef GCWINNT
          if (direction <= 0) {
#else
          if (direction > 0) {
               number=0;
          }
          else {
#endif
               rejectreq();
               return;
          }
#ifdef GCWINNT
          number=0;
#endif
     }
     else {
#ifdef GCWINNT
          if (direction < 0) {
#else
          if (direction >= 0) {
               number=atol(margv[1]);
          }
          else {
#endif
               rejectreq();
               return;
          }
#ifdef GCWINNT
          number=atol(margv[1]);
#endif
     }
     dfaSetBlk(game_file);
     if (direction == 0) {
          if (dfaQueryEQ(&number,0)) {
               dfaAbsRec(&game,0);
          }
          else {
               rejectreq();
               return;
          }
     }
     else {
          if (dfaQueryGT(&number,0)) {
               dfaAbsRec(&game,0);
          }
          else {
               rejectreq();
               return;
          }
     }
     memset(client_line,0,sizeof(struct clline));
     client_line->number=game.number;
     c2bcpy(client_line->white,game.white,CLUIDSIZ);
     c2bcpy(client_line->black,game.black,CLUIDSIZ);
     client_line->moves=game.moves;
     c2bcpy(client_line->last_date,game.last_date,8);
     c2bcpy(client_line->begun,game.begun,8);
     client_line->turn=game.turn;
     sprintf(namtmp->suffix,"gamlst %05d",client_line->number);
     rsp2read(namtmp,sizeof(struct clline),client_line,line_fda);
}

void
send_clients(                     /* send talk to client programs          */
#ifdef GCWINNT
SHORT number,
#else
int number,
#endif
char *text,
int except,
int except2)
{
     int i;
     char *buffer;

     buffer=alczer(TEXTLEN);
     stp4cs(text);
     strcpy(buffer,text);
     cnvd2s("sa=TTICHS;:tlking",namtmp);
     for (i=0 ; i < nterms ; i++) {
          if (client_game[i] && (usroff(i)->flags&ISGCSU)
           && (client_game[i] == number || number == -1) && i != except
           && i != except2 && qroom(i,3)) {
               senddpk(i,APPID,3,namtmp,-1,buffer,NULL);
          }
     }
     free(buffer);
}

void
client_valid(                     /* "validm": moves of a game or a piece  */
char *name)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     int col;
     int row;
     int side;
     char *next;
     char list[500];

     memset(list,0,sizeof(list));
     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     if (margc != 2 && margc != 4) {
          rejectreq();
          return;
     }
     number=atol(margv[1]);
     if (!read_game(number)) {
          rejectreq();
          return;
     }
     if (margc == 2) {
          show_valid(0,1);
     }
     else {
          col=atol(margv[2]);
          row=atol(margv[3]);
          if (col < 0 || col > 7 || row < 0 || row > 7) {
               rejectreq();
               return;
          }
          side=game.turn;
          rsptmp[0]='\0';
#ifdef GCWINNT
          if (game.board[col][row] < 10 && side == 0 && game.board[col][row]) {
               show_piece(col,row,game.board[col][row]);
               show_piece_moves(side,game.board[col][row],col,row,1);
               stp4cs(prfbuf);
               strcpy(rsptmp,prfbuf);
          }
          else if (game.board[col][row] > 10 && side == 1) {
#else
          if ((game.board[col][row] < 10 && side == 0 && game.board[col][row])
           || (game.board[col][row] > 10 && side == 1)) {
#endif
               show_piece(col,row,game.board[col][row]);
               show_piece_moves(side,game.board[col][row],col,row,1);
               stp4cs(prfbuf);
               strcpy(rsptmp,prfbuf);
          }
          next=rsptmp;
          while (next[0]) {
               if (next[0] == ':') {
                    strcat(list,spr("%c\t",next[0]));
                    next++;
               }
               else if (next[0] == ',') {
                    if (next[2]) {
                         strcat(list,"\t");
                         next++;
                    }
               }
               else if (next[0] != ' ') {
                    strcat(list,spr("%c",next[0]));
               }
               next++;
          }
          strcpy(rsptmp,list);
          if (strlen(rsptmp) > 2 && rsptmp[strlen(rsptmp)-1] == '\t') {
               rsptmp[strlen(rsptmp)-1]='\0';
          }
     }
     rsp2read(NULL,-1,rsptmp,NULL);
}

void
client_start(                     /* "stagam": start a game                */
char *name)
{
     int i;
     int black;
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     int last;

     load_client();
     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     if (margc > 2 || (margc == 2 && !sameas(margv[1],"BLACK"))) {
          rejectreq();
          return;
     }
     dfaSetBlk(game_file);
     setmbk(messages);
     if (ses->player.games >= max_games) {
          rejectreq();
          return;
     }
     black=0;
     if (margc == 2 && sameto(margv[1],"BLACK")) {
          black=1;
     }
     number=1;
     if (dfaAcqHI(&game,0)) {
          last=game.number+1;
          number=last;
          for (i=1 ; i < last ; i++) {
               if (!dfaQueryEQ(&i,0)) {
                    number=i;
                    break;
               }
          }
     }
     create_game(number);
     dfaAcqEQ(&game,&number,0);
     stzcpy((black ? game.black : game.white),usaptr->userid,UIDSIZ);
     game.status=(black ? WANTWHITE : WANTBLACK);
     dfaUpdate(&game);
     ses->game=game.number;
     ses->player.games++;
     save_player(usaptr->userid);
     dfaSetBlk(player_file);
     if (dfaQueryEQ(usaptr->userid,0)) {
          dfaAbsRec(NULL,0);
          dfaUpdate(&ses->player);
     }
     convert_game(game.number);
     rsp2read(NULL,sizeof(struct clgame),client_record,game_fda);
     tell_all(CHSBL58,usaptr->userid,game.number);
}

void
load_client(void)                 /* load_player() for the client program  */
{
     dfaSetBlk(player_file);
     if (!dfaAcqEQ(&ses->player,usaptr->userid,0)) {
          memset(&ses->player,0,sizeof(struct player));
          ses->player.ansi=1;
          ses->player.scroll=1;
          ses->player.rating=1000;
          ses->player.points=0;
          ses->player.wins=0;
          ses->player.losses=0;
          ses->player.draws=0;
          ses->player.announce=1;
          ses->player.game=0;
          ses->player.games=0;
          ses->player.finished=0;
          stzcpy(ses->player.userid,usaptr->userid,UIDSIZ);
          dfaInsert(&ses->player);
     }
}

void
client_scores(                    /* "hihsco": high scores, or one user    */
char *name)
{
     int count;

     count=0;
     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     dfaSetBlk(player_file);
     if (margc > 1) {
          rstrin();
          memset(&player,0,sizeof(struct player));
          if (dfaQueryEQ(margv[1],0)) {
               dfaAbsRec(&player,0);
               convert_score(0);
          }
          else {
               strncpy(player.userid,margv[1],CLUIDSIZ);
          }
          rsp2read(NULL,sizeof(struct clscore),client_high,score_fda);
     }
     else {
          memset(client_high,0,sizeof(struct clscore));
          if (dfaQueryHI(1)) {
               do {
                    dfaAbsRec(&player,1);
                    if (player.finished) {
                         convert_score(count);
                         count++;
                         if (count == HIGHROWS) {
                              break;
                         }
                    }
               } while (dfaQueryPR());
          }
          rsp2read(NULL,sizeof(client_high),client_high,scores_fda);
     }
}

void
convert_score(                    /* put player in client_high[]           */
int i)
{
     memset(&client_high[i],0,sizeof(struct clscore));
     c2bcpy(client_high[i].userid,player.userid,CLUIDSIZ);
     client_high[i].rating=player.rating;
     client_high[i].wins=player.wins;
     client_high[i].losses=player.losses;
     client_high[i].draws=player.draws;
     client_high[i].finished=player.finished;
}

void
client_last(                      /* "lstmov": the moves of a game         */
char *name)
{
     int number;
     char key[KEYLEN];
     int i;

     i=0;
     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     if (margc != 2 || !read_game(number=atol(margv[1]))) {
          rejectreq();
          return;
     }
     dfaSetBlk(move_file);
     memset(client_moves,0,sizeof(struct clmoves));
     client_moves->number=number;
     sprintf(key,"%03hd%04hd",number,0);
     if (dfaQueryGT(key,0)) {
          do {
               dfaAbsRec(&move,0);
               if (move.game != number) {
                    break;
               }
               c2bcpy(client_moves->white[i],move.white,CLMOVE);
               c2bcpy(client_moves->black[i],move.black,CLMOVE);
               i++;
          } while (dfaQueryNX());
     }
     client_moves->moves=game.moves;
     rsp2read(NULL,sizeof(struct clmoves),client_moves,moves_fda);
}

void
client_users(                     /* "lstusr": who watches a game          */
char *name)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     int i;
#ifdef GCWINNT
     SHORT found;
#else
     int found;
#endif
     struct user *user;

     found=0;
     strcpy(input,name);
     inplen=strlen(input);
     parsin();
     if (margc != 2 || !(number=atol(margv[1]))) {
          rejectreq();
          return;
     }
     rsptmp[0]='\0';
     for (i=0 ; i < nterms ; i++) {
          user=usroff(i);
          if ((user->state == chess_state && sesof(i)->game == number)
           || ((user->flags&ISGCSU) && client_game[i] == number)) {
               sprintf(&rsptmp[strlen(rsptmp)],"%s%s",(found ? "\t" : ""),
                       uacoff(i)->userid);
               found=1;
          }
     }
     rsp2read(NULL,-1,rsptmp,NULL);
}

void
client_all(void)                  /* "lstall": who watches which game      */
{
#ifdef GCWINNT
     SHORT found;
#else
     int found;
#endif
     int i;
     struct user *user;
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     found=0;
     rsptmp[0]='\0';
     for (i=0 ; i < nterms ; i++) {
          user=usroff(i);
          number=0;
          if (user->state == chess_state) {
               number=sesof(i)->game;
          }
          else if (user->flags&ISGCSU) {
               number=client_game[i];
          }
          if (number > 0) {
               sprintf(&rsptmp[strlen(rsptmp)],"%s%s\t%hd",
                       (found ? "\t" : ""),uacoff(i)->userid,number);
               found=1;
          }
     }
     rsp2read(NULL,-1,rsptmp,NULL);
}

void
update_clients(                   /* send a game to the clients in it      */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     int i;

     if (game.number == number || read_game(number)) {
          convert_game(number);
          cnvd2s("sa=TTICHS;:gamupd",namtmp);
          for (i=0 ; i < nterms ; i++) {
               if ((usroff(i)->flags&ISGCSU) && client_game[i] == number) {
                    senddpk(i,APPID,3,namtmp,sizeof(struct clgame),
                            client_record,game_fda);
               }
          }
     }
}

void
announce_turn(void)               /* the client logs on: is there a game?  */
{
     setmbk(messages);
     if (!is_activated() || !has_turn()) {
          addanno("");
     }
     else {
          addannom(getMsgBlk(ANNOMSG),APPID,"YOURTURN");
     }
}

void
client_join(                      /* "joigam": join a game                 */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
#ifdef GCWINNT
     if (!read_game(number)) {
          rejectreq();
          return;
     }
     load_client();
     if (ses->player.games >= max_games) {
          rejectreq();
          return;
     }
     if (game.status != WANTBLACK && game.status != WANTWHITE) {
          rejectreq();
          return;
     }
     if (!sameas(game.black,usaptr->userid)
      && !sameas(game.white,usaptr->userid)) {
          strcpy(game.begun,ncdate(today()));
          strcpy(game.last_date,ncdate(today()));
          ses->side=0;
          stzcpy((game.status == WANTBLACK ? game.black : game.white),
                 usaptr->userid,UIDSIZ);
          game.status=PLAYING;
          dfaSetBlk(game_file);
          dfaUpdate(&game);
          tell_game(game.number,usrnum,CHSBL45,usaptr->userid,
                    game.number);
          prfmlt(RIPBLACK,game.black);
          prfmlt(RIPWHITE,game.white);
          send_board(1,number,2);
          ses->player.games++;
          dfaSetBlk(player_file);
          if (dfaQueryEQ(usaptr->userid,0)) {
               dfaAbsRec(NULL,0);
               dfaUpdate(&ses->player);
#else
     if (read_game(number)) {
          load_client();
          if (ses->player.games < max_games
           && (game.status == WANTBLACK || game.status == WANTWHITE)
           && !sameas(game.black,usaptr->userid)
           && !sameas(game.white,usaptr->userid)) {
               strcpy(game.begun,ncdate(today()));
               strcpy(game.last_date,ncdate(today()));
               ses->side=0;
               stzcpy((game.status == WANTBLACK ? game.black : game.white),
                      usaptr->userid,UIDSIZ);
               game.status=PLAYING;
               dfaSetBlk(game_file);
               dfaUpdate(&game);
               tell_game(game.number,usrnum,CHSBL45,usaptr->userid,
                         game.number);
               prfmlt(RIPBLACK,game.black);
               prfmlt(RIPWHITE,game.white);
               send_board(1,number,2);
               ses->player.games++;
               dfaSetBlk(player_file);
               if (dfaQueryEQ(usaptr->userid,0)) {
                    dfaAbsRec(NULL,0);
                    dfaUpdate(&ses->player);
               }
               rejectreq();
               update_clients(number);
               return;
#endif
          }
#ifdef GCWINNT
          rejectreq();
          update_clients(number);
#endif
     }
#ifdef GCWINNT
     else {
          rejectreq();
     }
#else
     rejectreq();
#endif
}

void
send_input(                       /* send a move to the clients in a game  */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     int i;

     rstrin();
     cnvd2s("sa=TTICHS;:movupd",namtmp);
     for (i=0 ; i < nterms ; i++) {
          if ((usroff(i)->flags&ISGCSU) && client_game[i] == number
           && usrnum != i) {
               senddpk(i,APPID,3,namtmp,-1,input,NULL);
          }
     }
}

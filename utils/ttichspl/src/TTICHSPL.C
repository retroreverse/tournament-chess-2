/***************************************************************************
 *                                                                         *
 *   TTICHSPL.C                                                            *
 *                                                                         *
 *   Tournament Chess II (Tessier Technologies)                            *
 *   Custom data file conversion utility: TTICPL.DAT -> TTICPL2.DAT        *
 *                                                                         *
 ***************************************************************************/

#include "gcomm.h"
#include "excphand.h"
#include "majorbbs.h"
#include "dfcapi.h"

#define IDSTG  "TTICHSPL"
#define DSTDAT ((struct player *)dstbb->data)

_NOSCNS_

struct player {
     CHAR userid[UIDSIZ];
     SHORT games;
     LONG rating;
     SHORT wins;
     SHORT losses;
     SHORT draws;
     SHORT finished;
     ULONG points;
     ULONG lowest;
     SHORT announce;
     SHORT ansi;
     SHORT scroll;
     SHORT game;
};

INT
main(INT argc,CHAR *argv[])
{
     INT cvtflg,srcflg=0,dstflg=0,srclen;
     GBOOL fnd;
     ULONG totrec,currec;
     DOUBLE tmp;

TRY
     if (dfcCustInit(argc,argv,IDSTG) != 0) {
          catastro(dfcLastErr());
     }
     srclen=300;
     dfcOpenFiles(srclen,sizeof(struct player));
     totrec=dfaCountRec();
     if (!dfcChkDskSpc(totrec*srclen)) {
          catastro(dfcLastErr());
     }
     if (dfcSupFlags(&srcflg,&dstflg) != 0) {
          catastro(dfcLastErr());
     }
     for (fnd=dfaStepLO(NULL),currec=0L ; fnd ; fnd=dfaStepNX(NULL)) {
          dfcDspRecs(++currec,totrec);
          memset(dstbb->data,0,sizeof(struct player));
          takeInit(srcbb->data,dfaLastLen(),srcflg,dstflg);
          cvtflg=takeChar(DSTDAT->userid,UIDSIZ);
          cvtflg&=takeUtil(&tmp,sizeof(DOUBLE),doublesFDA);
          DSTDAT->rating=(LONG)tmp;
          cvtflg&=takeShort(&DSTDAT->wins,1);
          cvtflg&=takeShort(&DSTDAT->losses,1);
          cvtflg&=takeShort(&DSTDAT->draws,1);
          cvtflg&=takeShort(&DSTDAT->finished,1);
          cvtflg&=takeShort(&DSTDAT->games,1);
          cvtflg&=takeUtil(&tmp,sizeof(DOUBLE),doublesFDA);
          DSTDAT->points=(ULONG)tmp;
          cvtflg&=takeUtil(&tmp,sizeof(DOUBLE),doublesFDA);
          DSTDAT->lowest=(ULONG)tmp;
          cvtflg&=takeShort(&DSTDAT->announce,1);
          cvtflg&=takeShort(&DSTDAT->ansi,1);
          cvtflg&=takeShort(&DSTDAT->scroll,1);
          cvtflg&=takeShort(&DSTDAT->game,1);
          cvtflg&=takeChar(NULL,228);
          if (cvtflg&1) {
               dfaSetBlk(dstbb);
               dfaInsert(dstbb->data);
          }
          else {
               catastro("TTICHSPL: Error getting source data!");
          }
          dfaSetBlk(srcbb);
     }
     dfaClose(srcbb);
     dfaClose(dstbb);
     dfcClrRecs();
     clsvid();
EXCEPT
     return(0);
}

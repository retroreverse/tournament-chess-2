/***************************************************************************
 *                                                                         *
 *   LICENSE.H                                                             *
 *                                                                         *
 *   The activation check of Tournament Chess II, a part of CHESS.C.       *
 *   It stands in a file of its own so that it can be left out of a        *
 *   published copy.  Do not publish or commit it.                         *
 *                                                                         *
 ***************************************************************************/

#ifdef GCWINNT
long license_steps[3]={3263827L,1138113L,9514137L};
long license_factor=19L;
#else
long license_steps[3]={2946713L,7894201L,9483241L};
long license_factor=17L;
#endif

#ifdef GCWINNT
SHORT
#else
int
#endif
is_activated(void)                /* does the code fit this BBS?           */
{
     int i=0;
     unsigned long number;
     unsigned long factor;

     number=atol(bturno);
     factor=number*license_factor%100000007UL%9+1;
     number/=2;
     do {
          i++;
          number+=license_steps[i%3];
     } while (number < 101111112UL);
#ifdef GCWINNT
     return(number*factor == atol(activation));
#else
     if (number*factor == atol(activation)) {
          return(1);
     }
     return(0);
#endif
}

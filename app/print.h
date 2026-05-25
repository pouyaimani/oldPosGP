/*
 ============================================================================
  print.h
  Created on: Aug 30, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef PRINT_H_
#define PRINT_H_
/**************************************************************************************/
typedef struct
{
	Transaction transaction;
    TransactionType tt;
    int step;

    int itemIndex;
    QueryComponents qc;;

} Transaction4Print;

int checkPrinter(int _open, int _close);
int printSetting(int titleId);
int printConfiguration(int titleId, int showSucceed, char *lastTerminal);
int printKcvTicket(int step);

int printTransactionTicket(Transaction *trx, TransactionType tt, int step);
int printReverseTicket(Transaction *trx, TransactionType tt, int step);

int printTransactionsSummaryFirst (QueryComponents *qc);
int printTransactionsSummaryMiddle (QueryComponents *qc);
int printTransactionsSummaryLast (QueryComponents *qc);

int printTransactionsDetailFirst (QueryComponents *qc);
int printTransactionsDetailMiddle (QueryComponents *qc);
int printTransactionsDetailLast (QueryComponents *qc);
int printTransactionsDetailMicro (QueryComponents *qc);
int printTransactionsMicroFirst(QueryComponents *qc);
int printTransactionsMicroLast(QueryComponents *qc);

int printTransactionsTotal (QueryComponents *qc);

/**************************************************************************************/
#endif /* PRINT_H_ */

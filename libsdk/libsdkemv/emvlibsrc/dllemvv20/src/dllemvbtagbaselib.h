

#ifndef _DLLEMVBTAGBASELIB_H_
#define _DLLEMVBTAGBASELIB_H_


#define TAG_IIN                                   "\x42\x00\x00\x00"
#define TAG_CardAID                               "\x4F\x00\x00\x00"
#define TAG_AppLabel                              "\x50\x00\x00\x00"
#define TAG_PAYWAVESIGNCVM                        "\x55\x00\x00\x00"
#define TAG_PayPassTrack1Data                     "\x56\x00\x00\x00"
#define TAG_Track2Equ                             "\x57\x00\x00\x00"
#define TAG_PAN                                   "\x5A\x00\x00\x00"
#define TAG_CardHoldName                          "\x5F\x20\x00\x00"
#define TAG_AppExpireDate                         "\x5F\x24\x00\x00"
#define TAG_AppEffectDate                         "\x5F\x25\x00\x00"
#define TAG_IssuCountryCode                       "\x5F\x28\x00\x00"
#define TAG_TransCurcyCode                        "\x5F\x2A\x00\x00"
#define TAG_LangPrefer                            "\x5F\x2D\x00\x00"
#define TAG_ServiceCode                           "\x5F\x30\x00\x00"
#define TAG_PANSeq                                "\x5F\x34\x00\x00"
#define TAG_TransCurcyExp                         "\x5F\x36\x00\x00"
#define TAG_IssuerURL                             "\x5F\x50\x00\x00"
#define TAG_IssuCountryCodeA2                     "\x5F\x55\x00\x00"
#define TAG_IssuCountryCodeA3                     "\x5F\x56\x00\x00"
#define TAG_AccountType                           "\x5F\x57\x00\x00"
#define TAG_APPTemplate                           "\x61\x00\x00\x00"
#define TAG_FCITemplate                           "\x6F\x00\x00\x00"
#define TAG_AEFDataTemplate                       "\x70\x00\x00\x00"
#define TAG_SCRIPT1                               "\x71\x00\x00\x00"
#define TAG_SCRIPT2                               "\x72\x00\x00\x00"
#define TAG_RMTF2                                 "\x77\x00\x00\x00"
#define TAG_RMTF1                                 "\x80\x00\x00\x00"
#define TAG_AmtAuthBin                            "\x81\x00\x00\x00"
#define TAG_AIP                                   "\x82\x00\x00\x00"
#define TAG_CommandTemplate                       "\x83\x00\x00\x00"
#define TAG_DFName                                "\x84\x00\x00\x00"
#define TAG_PUREOption2                           "\x85\x00\x00\x00"
#define TAG_AppPriority                           "\x87\x00\x00\x00"
#define TAG_AuthorCode                            "\x89\x00\x00\x00"
#define TAG_AuthRespCode                          "\x8A\x00\x00\x00"
#define TAG_CDOL1                                 "\x8C\x00\x00\x00"
#define TAG_CDOL2                                 "\x8D\x00\x00\x00"
#define TAG_CVMList                               "\x8E\x00\x00\x00"
#define TAG_CAPKI                                 "\x8F\x00\x00\x00"
#define TAG_IPKCert                               "\x90\x00\x00\x00"
#define TAG_IssuerAuthenData                      "\x91\x00\x00\x00"
#define TAG_IPKRem                                "\x92\x00\x00\x00"
#define TAG_SignStatAppData                       "\x93\x00\x00\x00"
#define TAG_AFL                                   "\x94\x00\x00\x00"
#define TAG_TVR                                   "\x95\x00\x00\x00"
#define TAG_TDOL                                  "\x97\x00\x00\x00"
#define TAG_TCHashValue                           "\x98\x00\x00\x00"
#define TAG_PIN                                   "\x99\x00\x00\x00"
#define TAG_TransDate                             "\x9A\x00\x00\x00"
#define TAG_TSI                                   "\x9B\x00\x00\x00"
#define TAG_TransTypeValue                        "\x9C\x00\x00\x00"
#define TAG_DDFName                               "\x9D\x00\x00\x00"
#define TAG_AcquireID                             "\x9F\x01\x00\x00"
#define TAG_AmtAuthNum                            "\x9F\x02\x00\x00"
#define TAG_AmtOtherNum                           "\x9F\x03\x00\x00"
#define TAG_AmtOtherBin                           "\x9F\x04\x00\x00"
#define TAG_AppDiscretData                        "\x9F\x05\x00\x00"
#define TAG_TermAID                               "\x9F\x06\x00\x00"
#define TAG_AUC                                   "\x9F\x07\x00\x00"
#define TAG_AppVer                                "\x9F\x08\x00\x00"
#define TAG_AppVerNum                             "\x9F\x09\x00\x00"
#define TAG_AppSelectRegPropData                  "\x9F\x0A\x00\x00"
#define TAG_CardHoldNameExt                       "\x9F\x0B\x00\x00"
#define TAG_IINE                                  "\x9F\x0C\x00\x00"
#define TAG_IACDefault                            "\x9F\x0D\x00\x00"
#define TAG_IACDenial                             "\x9F\x0E\x00\x00"
#define TAG_IACOnline                             "\x9F\x0F\x00\x00"
#define TAG_IssuAppData                           "\x9F\x10\x00\x00"
#define TAG_ICTI                                  "\x9F\x11\x00\x00"
#define TAG_AppPreferName                         "\x9F\x12\x00\x00"
#define TAG_LOATC                                 "\x9F\x13\x00\x00"
#define TAG_LCOL                                  "\x9F\x14\x00\x00"
#define TAG_MerchCateCode                         "\x9F\x15\x00\x00"
#define TAG_MerchID                               "\x9F\x16\x00\x00"
#define TAG_PINTryCount                           "\x9F\x17\x00\x00"
#define TAG_TokenReqID                            "\x9F\x19\x00\x00"
#define TAG_CountryCode                           "\x9F\x1A\x00\x00"
#define TAG_FloorLimit                            "\x9F\x1B\x00\x00"
#define TAG_TermID                                "\x9F\x1C\x00\x00"
#define TAG_TRMData                               "\x9F\x1D\x00\x00"   //?20150612
#define TAG_IFD_SN                                "\x9F\x1E\x00\x00"
#define TAG_Track1Discret                         "\x9F\x1F\x00\x00"
#define TAG_Track2Discret                         "\x9F\x20\x00\x00"
#define TAG_TransTime                             "\x9F\x21\x00\x00"
#define TAG_TermCAPKI                             "\x9F\x22\x00\x00"
#define TAG_UCOL                                  "\x9F\x23\x00\x00"
#define TAG_PayAccountRef                         "\x9F\x24\x00\x00"
#define TAG_Last4DigsOfPan                        "\x9F\x25\x00\x00"
#define TAG_AppCrypt                              "\x9F\x26\x00\x00"
#define TAG_CryptInfo                             "\x9F\x27\x00\x00"
#define TAG_KernelId                              "\x9F\x2A\x00\x00"
#define TAG_ICCPIN_EPKCert                        "\x9F\x2D\x00\x00"
#define TAG_ICCPIN_EPKExp                         "\x9F\x2E\x00\x00"
#define TAG_ICCPIN_EPKRem                         "\x9F\x2F\x00\x00"
#define TAG_IPKExp                                "\x9F\x32\x00\x00"
#define TAG_TermCapab                             "\x9F\x33\x00\x00"
#define TAG_CVMResult                             "\x9F\x34\x00\x00"
#define TAG_TermType                              "\x9F\x35\x00\x00"
#define TAG_ATC                                   "\x9F\x36\x00\x00"
#define TAG_UnpredictNum                          "\x9F\x37\x00\x00"
#define TAG_PDOL                                  "\x9F\x38\x00\x00"
#define TAG_POSEntryMode                          "\x9F\x39\x00\x00"
#define TAG_AmtReferCurcy                         "\x9F\x3A\x00\x00"
#define TAG_AppReferCurcy                         "\x9F\x3B\x00\x00"
#define TAG_TransReferCurcyCode                   "\x9F\x3C\x00\x00"
#define TAG_TransReferCurcyExp                    "\x9F\x3D\x00\x00"
#define TAG_TermAddCapab                          "\x9F\x40\x00\x00"
#define TAG_TransSeqCount                         "\x9F\x41\x00\x00"
#define TAG_AppCurcyCode                          "\x9F\x42\x00\x00"
#define TAG_AppReferCurcyExp                      "\x9F\x43\x00\x00"
#define TAG_AppCurcyExp                           "\x9F\x44\x00\x00"
#define TAG_DataAuthCode                          "\x9F\x45\x00\x00"
#define TAG_ICCPKCert                             "\x9F\x46\x00\x00"
#define TAG_ICCPKExp                              "\x9F\x47\x00\x00"
#define TAG_ICCPKRem                              "\x9F\x48\x00\x00"
#define TAG_DDOL                                  "\x9F\x49\x00\x00"
#define TAG_SDATagList                            "\x9F\x4A\x00\x00"
#define TAG_SignDynAppData                        "\x9F\x4B\x00\x00"
#define TAG_ICCDynNum                             "\x9F\x4C\x00\x00"
#define TAG_LogEntry                              "\x9F\x4D\x00\x00"
#define TAG_paywavemerchantname                   "\x9F\x4E\x00\x00"
#define TAG_merchantname                          "\x9F\x4E\x00\x00"
#define TAG_LogFormat                             "\x9F\x4F\x00\x00"
#define TAG_OfflineAccumulatorBalance             "\x9F\x50\x00\x00"
#define TAG_COTAOfflineBalance                    "\x9F\x50\x00\x00"
#define TAG_AppDualCurrencyCode                   "\x9F\x50\x00\x00"
#define TAG_DRDOL                                 "\x9F\x51\x00\x00"
#define TAG_CVRInIAD                              "\x9F\x52\x00\x00"
#define TAG_MCHIPTransCateCode                    "\x9F\x53\x00\x00"
//#define TAG_DiscoverCLCVR                         "\x9F\x53\x00\x00"  //这个在9F10 开始的第四个字节里
#define TAG_DSODSCard                             "\x9F\x54\x00\x00"
#define TAG_PaywaveAppProgId                      "\x9F\x5A\x00\x00"
#define TAG_ExpressMembProdId                     "\x9F\x5A\x00\x00"
#define TAG_DSDOL                                 "\x9F\x5B\x00\x00"
#define TAG_IssuerScriptREsult                    "\x9F\x5B\x00\x00"
#define TAG_ExpressProdMembNum                    "\x9F\x5B\x00\x00"
#define TAG_DSOperatorID                          "\x9F\x5C\x00\x00"
#define TAG_qPBOCOfflineSpendAmount               "\x9F\x5D\x00\x00"
#define TAG_AppCapabilitiesInfor                  "\x9F\x5D\x00\x00"
#define TAG_DSID                                  "\x9F\x5E\x00\x00"
#define TAG_DSSlotAvail                           "\x9F\x5F\x00\x00"
#define TAG_PaypassCVC3Track1                     "\x9F\x60\x00\x00"
#define TAG_PaypassCVC3Track2                     "\x9F\x61\x00\x00"
#define TAG_CardHoldIdNo                          "\x9F\x61\x00\x00"
#define TAG_PaypassPCVC3Track1                    "\x9F\x62\x00\x00"
#define TAG_CardHoldIdType                        "\x9F\x62\x00\x00"
#define TAG_PaypassPunatcTrack1                   "\x9F\x63\x00\x00"
#define TAG_CardIdentifyInfo                      "\x9F\x63\x00\x00"
#define TAG_Paypassnatctrack1                     "\x9F\x64\x00\x00"
#define TAG_PaypassPcvc3Track2                    "\x9F\x65\x00\x00"
#define TAG_TermTransPredicable                   "\x9F\x66\x00\x00"
#define TAG_PaypassPunatcTrack2                   "\x9F\x66\x00\x00"
#define TAG_PaypassNatcTrack2                     "\x9F\x67\x00\x00"
#define TAG_ExpressFormFactor                     "\x9F\x67\x00\x00"
#define TAG_PaywaveCardAuthData                   "\x9F\x69\x00\x00"
#define TAG_qPBOCUndfinedParam                    "\x9F\x69\x00\x00"
#define TAG_paypassun                             "\x9F\x6A\x00\x00"
#define TAG_PaypassMagTrack2                      "\x9F\x6B\x00\x00"
#define TAG_CardTransPredicable                   "\x9F\x6C\x00\x00"
#define TAG_paypassMagAppVer                      "\x9F\x6D\x00\x00"
#define TAG_ECResetThreshold                      "\x9F\x6D\x00\x00"
#define TAG_ExpressClsReaderCap                   "\x9F\x6D\x00\x00"
#define TAG_FormFactIndicator                     "\x9F\x6E\x00\x00"
#define TAG_PaypassThirdPartyData                 "\x9F\x6E\x00\x00"
#define TAG_ExpressEnhancedCtlRdCap               "\x9F\x6E\x00\x00"
#define TAG_DSSlotManage                          "\x9F\x6F\x00\x00"
#define TAG_CardIfAndPayCap                       "\x9F\x70\x00\x00"
#define TAG_ProtectedDataEnvelope1                "\x9F\x70\x00\x00"
#define TAG_GDDOL                                 "\x9F\x70\x00\x00"
#define TAG_MIRCDAResult                          "\x9F\x70\x00\x00"
#define TAG_GDDOLResultBuf                        "\x9F\x71\x00\x00"
#define TAG_ProtectedDataEnvelope2                "\x9F\x71\x00\x00"
#define TAG_ExpressMobileCVMResults               "\x9F\x71\x00\x00"
#define TAG_DiscoverCardProcReq                   "\x9F\x71\x00\x00"
#define TAG_MIRCardProcReq                        "\x9F\x71\x00\x00"
#define TAG_ProtectedDataEnvelope3                "\x9F\x72\x00\x00"
#define TAG_MemSlotIdent                          "\x9F\x72\x00\x00"
#define TAG_ProtectedDataEnvelope4                "\x9F\x73\x00\x00"
#define TAG_PUREIssuerScriptResults               "\x9F\x73\x00\x00"
#define TAG_PUREDEUpdateResult                    "\x9F\x74\x00\x00"
#define TAG_ProtectedDataEnvelope5                "\x9F\x74\x00\x00"
#define TAG_VLPIssuAuthorCode                     "\x9F\x74\x00\x00"
#define TAG_UnprotectedDataEnvelope1              "\x9F\x75\x00\x00"
#define TAG_PUREEchoCardId                        "\x9F\x75\x00\x00"
#define TAG_UnprotectedDataEnvelope2              "\x9F\x76\x00\x00"
#define TAG_PURETerminalTransData                 "\x9F\x76\x00\x00"
#define TAG_PURETerminalDediData                  "\x9F\x77\x00\x00"
#define TAG_UnprotectedDataEnvelope3              "\x9F\x77\x00\x00"
#define TAG_MaxECCashBalance                      "\x9F\x77\x00\x00"
#define TAG_APPSpecVersion                        "\x9F\x77\x00\x00"
#define TAG_UnprotectedDataEnvelope4              "\x9F\x78\x00\x00"
#define TAG_UnprotectedDataEnvelope5              "\x9F\x79\x00\x00"
#define TAG_VLPAvailableFund                      "\x9F\x79\x00\x00"
#define TAG_VLPIndicator                          "\x9F\x7A\x00\x00"
#define TAG_VLPTransLimit                         "\x9F\x7B\x00\x00"
#define TAG_CustomerExclusiveData                 "\x9F\x7C\x00\x00"
#define TAG_paypassMerchantCustomData             "\x9F\x7C\x00\x00"
#define TAG_DSSummary1                            "\x9F\x7D\x00\x00"
#define TAG_CardProductDetails                    "\x9F\x7D\x00\x00"
#define TAG_MobileSupportIndicator                "\x9F\x7E\x00\x00"
#define TAG_DSUnpredictableNumber                 "\x9F\x7F\x00\x00"
#define TAG_MIRDSPKDisData                        "\x9F\x80\x00\x00"
#define TAG_PUREMemSlotUpdateEntryType1           "\xA2\x00\x00\x00"
#define TAG_PUREMemSlotUpdateEntryType2           "\xA3\x00\x00\x00"
#define TAG_PUREMemSlotUpdateEntryType3           "\xA4\x00\x00\x00"
#define TAG_FCIProterty                           "\xA5\x00\x00\x00"
#define TAG_FCIDisData                            "\xBF\x0C\x00\x00"
#define TAG_DiscoverUpdateTemplate                "\xBF\x10\x00\x00"
#define TAG_DiscoverDataStoreTemplate             "\xBF\x11\x00\x00"
#define TAG_SignedAppTags                         "\xBF\x61\x00\x00"
#define TAG_UnsignedAppTags                       "\xBF\x62\x00\x00"
#define TAG_PUREMemSlotUpdateTemplate             "\xBF\x70\x00\x00"
#define TAG_PUREMemSlotReadTemplate               "\xBF\x71\x00\x00"
#define TAG_PURECCID                              "\xC5\x00\x00\x00"
#define TAG_PURETTPI                              "\xC7\x00\x00\x00"
#define TAG_PURECRMCurrencyCode                   "\xCD\x00\x00\x00"



#define TAG_DiscoverOfflineBalance                "\xD1\x00\x00\x00"
#define TAG_PAYWAVEAP_RCTL                        "\xDF\x00\x00\x00"
#define TAG_PAYWAVEAP_CVMLimit                    "\xDF\x01\x00\x00"
#define TAG_PUREPropDataElement1                  "\xDF\x01\x00\x00"
#define TAG_PAYWAVEAP_FloorLimit                  "\xDF\x02\x00\x00"
#define TAG_PUREPropDataElement2                  "\xDF\x02\x00\x00"
#define TAG_PAYWAVEAP_EDDAVersion                 "\xDF\x03\x00\x00"
#define TAG_PUREPropDataElement3                  "\xDF\x03\x00\x00"
#define TAG_PAYWAVEAP_CVMREQ                      "\xDF\x04\x00\x00"
#define TAG_PUREPropDataElement4                  "\xDF\x04\x00\x00"
#define TAG_PAYWAVEAP_DispOfflineFundInd          "\xDF\x05\x00\x00"
#define TAG_PUREPropDataElement5                  "\xDF\x05\x00\x00"
#define TAG_PaywaveRCP                            "\xDF\x06\x00\x00"
#define TAG_PUREPropDataElement6                  "\xDF\x06\x00\x00"
#define TAG_PUREPropDataElement7                  "\xDF\x07\x00\x00"
#define TAG_PUREPropDataElement8                  "\xDF\x08\x00\x00"
#define TAG_PUREPropDataElement9                  "\xDF\x09\x00\x00"
#define TAG_PUREPropDataElementA                  "\xDF\x0A\x00\x00"

#define TAG_IssuerNonFinancialData01              "\xDF\x01\x00\x00"
#define TAG_IssuerNonFinancialData02              "\xDF\x02\x00\x00"
#define TAG_IssuerNonFinancialData03              "\xDF\x03\x00\x00"
#define TAG_IssuerNonFinancialData04              "\xDF\x04\x00\x00"
#define TAG_IssuerNonFinancialData05              "\xDF\x05\x00\x00"
#define TAG_IssuerNonFinancialData06              "\xDF\x06\x00\x00"
#define TAG_IssuerNonFinancialData07              "\xDF\x07\x00\x00"
#define TAG_IssuerNonFinancialData08              "\xDF\x08\x00\x00"
#define TAG_IssuerNonFinancialData09              "\xDF\x09\x00\x00"
#define TAG_IssuerNonFinancialData0A              "\xDF\x0A\x00\x00"
#define TAG_IssuerNonFinancialData0B              "\xDF\x0B\x00\x00"
#define TAG_IssuerNonFinancialData0C              "\xDF\x0C\x00\x00"
#define TAG_IssuerNonFinancialData0D              "\xDF\x0D\x00\x00"
#define TAG_IssuerNonFinancialData0E              "\xDF\x0E\x00\x00"
#define TAG_IssuerNonFinancialData0F              "\xDF\x0F\x00\x00"
#define TAG_IssuerNonFinancialData10              "\xDF\x10\x00\x00"
#define TAG_IssuerNonFinancialData11              "\xDF\x11\x00\x00"
#define TAG_IssuerNonFinancialData12              "\xDF\x12\x00\x00"
#define TAG_IssuerNonFinancialData13              "\xDF\x13\x00\x00"
#define TAG_IssuerNonFinancialData14              "\xDF\x14\x00\x00"
#define TAG_IssuerNonFinancialData15              "\xDF\x15\x00\x00"
#define TAG_IssuerNonFinancialData16              "\xDF\x16\x00\x00"
#define TAG_IssuerNonFinancialData17              "\xDF\x17\x00\x00"
#define TAG_IssuerNonFinancialData18              "\xDF\x18\x00\x00"
#define TAG_IssuerNonFinancialData19              "\xDF\x19\x00\x00"
#define TAG_IssuerNonFinancialData1A              "\xDF\x1A\x00\x00"
#define TAG_IssuerNonFinancialData1B              "\xDF\x1B\x00\x00"
#define TAG_IssuerNonFinancialData1C              "\xDF\x1C\x00\x00"
#define TAG_IssuerNonFinancialData1D              "\xDF\x1D\x00\x00"
#define TAG_IssuerNonFinancialData1E              "\xDF\x1E\x00\x00"
#define TAG_IssuerNonFinancialData1F              "\xDF\x1F\x00\x00"
#define TAG_DiscoverCardFeatureVer                "\xDF\x3A\x00\x00"
#define TAG_DiscoverCardFeatureDesc               "\xDF\x3B\x00\x00"
#define TAG_DiscoverExtendLogData                 "\xDF\x3C\x00\x00"
#define TAG_DiscoverDataStoreDir                  "\xDF\x3D\x00\x00"
#define TAG_DiscoverCardID                        "\xDF\x3E\x00\x00"
#define TAG_DiscoverDataStore                     "\xDF\x3F\x00\x00"
#define TAG_MIRTRC                                "\xDF\x41\x00\x00"
#define TAG_POSCII                                "\xDF\x4B\x00\x00"
#define TAG_CirqueLogEntry                        "\xDF\x4D\x00\x00"
#define TAG_MIRTerminalFloorLimit                 "\xDF\x51\x00\x00"
#define TAG_MIRTerminalNoCVMLimit                 "\xDF\x52\x00\x00"
#define TAG_MIRTerminalNonCDCVMLimit              "\xDF\x53\x00\x00"
#define TAG_MIRTerminalCDCVMLimit                 "\xDF\x54\x00\x00"
#define TAG_MIRTPMCap                             "\xDF\x55\x00\x00"
#define TAG_MIRTransRecoveryLimit                 "\xDF\x56\x00\x00"
#define TAG_DSInputCARD                           "\xDF\x60\x00\x00"
#define TAG_DSDigestH                             "\xDF\x61\x00\x00"
#define TAG_DSODSInfo                             "\xDF\x62\x00\x00"
#define TAG_DSODSTerm                             "\xDF\x63\x00\x00"
#define TAG_ODAalgrthFlag                         "\xDF\x69\x00\x00"
#define TAG_ODOL                                  "\xDF\x6F\x00\x00"
#define TAG_ApplicationInfo                       "\xDF\x70\x00\x00"
#define TAG_DiscoverProgId                        "\xDF\x70\x00\x00"
#define TAG_TransProcessMode                      "\xDF\x71\x00\x00"
#define TAG_DiscoverValAddTax1                    "\xDF\x71\x00\x00"
#define TAG_DiscoverValAddTax2                    "\xDF\x72\x00\x00"
#define TAG_IssuerCertSerialNo                    "\xDF\x73\x00\x00"
#define TAG_KVR                                   "\xDF\x74\x00\x00"
#define TAG_DSSummary2                            "\xDF\x81\x01\x00"
#define TAG_DSSummary3                            "\xDF\x81\x02\x00"
#define TAG_BalanceBeforeGAC                      "\xDF\x81\x04\x00"
#define TAG_BalanceAfterGAC                       "\xDF\x81\x05\x00"
#define TAG_PaypassDataNeeded                     "\xDF\x81\x06\x00"
#define TAG_CDOL1RelatedData                      "\xDF\x81\x07\x00"
#define TAG_DSACType                              "\xDF\x81\x08\x00"
#define TAG_DSInputTerm                           "\xDF\x81\x09\x00"
#define TAG_DSODSInfoReader                       "\xDF\x81\x0A\x00"
#define TAG_DSSummaryStatus                       "\xDF\x81\x0B\x00"
#define TAG_KernelID                              "\xDF\x81\x0C\x00"
#define TAG_DSVNTerm                              "\xDF\x81\x0D\x00"
#define TAG_POSTGACPDS                            "\xDF\x81\x0E\x00"
#define TAG_PREGACPDS                             "\xDF\x81\x0F\x00"
#define TAG_ProfirstWF                            "\xDF\x81\x10\x00"
#define TAG_PDOLData                              "\xDF\x81\x11\x00"
#define TAG_TagsToRead                            "\xDF\x81\x12\x00"
#define TAG_DRDOLRelatedData                      "\xDF\x81\x13\x00"
#define TAG_ReferenceControlParameter             "\xDF\x81\x14\x00"
#define TAG_ErrorIndication                       "\xDF\x81\x15\x00"
#define TAG_UserInterReqData                      "\xDF\x81\x16\x00"
#define TAG_CARDINPUTCAP                          "\xDF\x81\x17\x00"
#define TAG_PAYPASSCVMRequired                    "\xDF\x81\x18\x00"
#define TAG_PAYPASSNOCVMRequired                  "\xDF\x81\x19\x00"
#define TAG_TermUDOL                              "\xDF\x81\x1A\x00"
#define TAG_KernelConfiguration                   "\xDF\x81\x1B\x00"
#define TAG_MaxLifeTimeTornLog                    "\xDF\x81\x1C\x00"
#define TAG_MaxNumTornLog                         "\xDF\x81\x1D\x00"
#define TAG_magcvmrequirer                        "\xDF\x81\x1E\x00"
#define TAG_SecurityCapability                    "\xDF\x81\x1F\x00"
#define TAG_TACDefault                            "\xDF\x81\x20\x00"
#define TAG_TACDenial                             "\xDF\x81\x21\x00"
#define TAG_TACOnline                             "\xDF\x81\x22\x00"
#define TAG_clessofflinelimitamt                  "\xDF\x81\x23\x00"
#define TAG_clessofflineamt                       "\xDF\x81\x24\x00"
#define TAG_ondevRTCL                             "\xDF\x81\x25\x00"
#define TAG_termcvm_limit                         "\xDF\x81\x26\x00"
#define TAG_TimeOutValue                          "\xDF\x81\x27\x00"
#define TAG_IDSStatus                             "\xDF\x81\x28\x00"
#define TAG_OutcomeParameterSet                   "\xDF\x81\x29\x00"
#define TAG_Paypassconverttrack1                  "\xDF\x81\x2A\x00"
#define TAG_Paypassconverttrack2                  "\xDF\x81\x2B\x00"
#define TAG_magnocvmrequirer                      "\xDF\x81\x2C\x00"
#define TAG_MessageHoldTime                       "\xDF\x81\x2D\x00"
#define TAG_HoldTimeValue                         "\xDF\x81\x30\x00"
#define TAG_MinimRelayPeriod                      "\xDF\x81\x32\x00"
#define TAG_MaximRelayPeriod                      "\xDF\x81\x33\x00"
#define TAG_TermExpectTimeForRelayC               "\xDF\x81\x34\x00"
#define TAG_TermExpectTimeForRelayR               "\xDF\x81\x35\x00"
#define TAG_RelayAccuracyThreshold                "\xDF\x81\x36\x00"
#define TAG_RelayMismatchThreshold                "\xDF\x81\x37\x00"
#define TAG_PUREPOSLongtapTimeout                 "\xDF\x81\x38\x00"
#define TAG_PUREPOSTimeout                        "\xDF\x81\x39\x00"
#define TAG_TerminalRelayEntropy                  "\xDF\x83\x01\x00"
#define TAG_DeviceRelayEntropy                    "\xDF\x83\x02\x00"
#define TAG_MinTimeForRelay                       "\xDF\x83\x03\x00"
#define TAG_MaxTimeForRelay                       "\xDF\x83\x04\x00"
#define TAG_DEVEstimatedTimeForRelay              "\xDF\x83\x05\x00"
#define TAG_MeasuredRelayProcessTime              "\xDF\x83\x06\x00"
#define TAG_RRPCounter                            "\xDF\x83\x07\x00"
#define TAG_MIRTACDenial                          "\xFF\x01\x00\x00"
#define TAG_MIRTACOnline                          "\xFF\x02\x00\x00"
#define TAG_MIRTACDefault                         "\xFF\x03\x00\x00"
#define TAG_MIRDataExchangeTagList                "\xFF\x04\x00\x00"
#define TAG_MIRAllowExpiredCard                   "\xFF\x1A\x00\x00"
#define TAG_MIRThresholdAppExpDate                "\xFF\x1B\x00\x00"
#define TAG_TornRecord                            "\xFF\x81\x01\x00"
#define TAG_WriteBeforeGAC                        "\xFF\x81\x02\x00"
#define TAG_WriteAfterGAC                         "\xFF\x81\x03\x00"
#define TAG_PaypassDataToSend                     "\xFF\x81\x04\x00"
#define TAG_PaypassDataRecord                     "\xFF\x81\x05\x00"
#define TAG_DiscretionaryData                     "\xFF\x81\x06\x00"
#define TAG_TermDDOL                              "\xFF\x81\x07\x00"
#define TAG_CheckRedundantData                    "\xFF\x81\x08\x00"
#define TAG_TermTDOL                              "\xFF\x81\x09\x00"
#define TAG_Threshold                             "\xFF\x81\x0A\x00"
#define TAG_MaxTargetPercent                      "\xFF\x81\x0B\x00"
#define TAG_TargetPercent                         "\xFF\x81\x0C\x00"
#define TAG_bShowRandNum                          "\xFF\x81\x0D\x00"
#define TAG_bForceOnline                          "\xFF\x81\x0E\x00"
#define TAG_MIRDEDataToTerminal                   "\xFF\x81\x53\x00"
#define TAG_MIRODOLRelatedData                    "\xFF\x81\x54\x00"
#define TAG_ExpressTrack1Data                     "\xFF\x81\x60\x00"
#define TAG_ExpressTrack2Data                     "\xFF\x81\x61\x00"
#define TAG_ExpressDRLDefault                     "\xFF\x81\x63\x00"
#define TAG_ExpressDRLSets                        "\xFF\x81\x64\x00"
#define TAG_PUREATDTOL                              "\xFF\x81\x65\x00"
#define TAG_PURECLSCap                            "\xFF\x81\x66\x00"
#define TAG_PURECLSPosImpOptions                  "\xFF\x81\x67\x00"
#define TAG_PUREMTOL                              "\xFF\x81\x68\x00"


#define TAG_SCRIPT71RESULT                        "\xFF\x81\x71\x00"
#define TAG_SCRIPT72RESULT                        "\xFF\x81\x72\x00"
#define TAG_CDOL2RelatedData                      "\xFF\x81\x73\x00"
#define TAG_SupportTermCheck                      "\xFF\x81\x74\x00"
#define TAG_DDOLRelatedData                       "\xFF\x81\x75\x00"
#define TAG_ICCPIN_EPKModul                       "\xFF\x81\x76\x00"
#define TAG_BLACKLISTSM3_ENABLE                   "\xFF\x81\x77\x00"
#define TAG_PAYPSS_TAGSTOREADYET                  "\xFF\x81\x78\x00"
#define TAG_PAYPSS_TAGSWYETAGAC                   "\xFF\x81\x79\x00"
#define TAG_PAYPSS_TAGSWYETBGAC                   "\xFF\x81\x7A\x00"


#define TAG_DISCOVER_DataContainerReadList        "\xFF\x81\x7B\x00"
#define TAG_EXPRESS_UNRANGE                       "\xFF\x81\x7C\x00"
#define TAG_DISCOVER_StorWriteCommitCtrl          "\xFF\x81\x7D\x00"
#define TAG_DISCOVER_DataContainerRecords         "\xFF\x81\x7E\x00"
#define TAG_DISCOVER_DataStorWResults             "\xFF\x81\x7F\x00"

#define TAG_PAYWAVE_TRANSRESULT                   "\xC1\x01\x00\x00"




//#define TAG_Script7172Data                        "\xFF\x81\x51\x00"  //71 72



#define TAGUPDATECONDITION_DET       0x80
#define TAGUPDATECONDITION_K         0x40
#define TAGUPDATECONDITION_ACT       0x10
#define TAGUPDATECONDITION_RA        0x20


#define TAGFORMAT_N      1
#define TAGFORMAT_B      2
#define TAGFORMAT_ANS    4
#define TAGFORMAT_CN     8
#define TAGFORMAT_AN     0x10



#define TAGTYPE_ALL          0xFFFFFFFF
#define TAGTYPE_PAYPASS      0x01
#define TAGTYPE_PAYWAVE      0x02
#define TAGTYPE_QPBOC        0x04
#define TAGTYPE_MIR          0x08
//#define TAGTYPE_PAYPASS_DET  0x08
#define TAGTYPE_EMV          0x10
#define TAGTYPE_EXPRESS      0x20
#define TAGTYPE_DISCOVER     0x40
#define TAGTYPE_PURE         0x80
#define TAGTYPE_NULL         0x80000000


#define TAGNOTEXIST  0
#define TAGEMPTY     1
#define TAGEXIST     2


typedef struct _EMVTAG
{
	unsigned char Tag[4];
}EMVTAG;

typedef struct{
	
	unsigned char Tag[4];
	unsigned char updatecondition;
	unsigned short minlen;
	unsigned short maxlen;
	unsigned char datafomat;
	unsigned int  SupAppType;
	
}EMVTAGITEM;


typedef struct{
	
	unsigned char Tag[4];
	unsigned char updatecondition;
	unsigned short minlen;
	unsigned short maxlen;
	unsigned char datafomat;
	unsigned int  SupAppType;
	unsigned short len;
	unsigned char *data;
	
}EMVTAGCVLITEM;



extern int EMVB_TagBaseLib_read(unsigned char *tag,unsigned char taglen,int apptype,EMVTAGCVLITEM *emvtagitem);
//extern void emvbtest_EMVB_TagBaseLib_read(void);

//extern void emvbtest_gEMVTagBaseLibdebug_enable(void);
extern int EMVB_TagBaseLib_Select(unsigned int tagtype);

#endif




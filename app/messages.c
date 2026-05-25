/*
 ============================================================================
  messages.c
  Created on: Aug 29, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "messages.h"
/**************************************************************************************/
#define BANK_MARKAZI				"اداره معاملات بانک مرکزی"
#define BANK_SANAT_MADAN			"بانک صنعت و معدن"
#define BANK_MELLAT					"بانک ملت"
#define BANK_REFAH					"بانک رفاه کارگران"
#define BANK_MASKAN					"بانک مسکن"
#define BANK_SEPAH					"بانک سپه"
#define BANK_KESHAVARZI				"بانک کشاورزی"
#define BANK_MELLI					"بانک ملی ایران"
#define BANK_TEJARAT				"بانک تجارت"
#define BANK_SADERAT				"بانک صادرات ایران"
#define BANK_SADERAT_IRAN			"بانک توسعه صادرات ایران"
#define BANK_POST					"پست بانک"
#define BANK_TOSEH_TAAVON			"بانک توسعه تعاون"
#define BANK_TOSEH_SADERAT			"بانک توسعه صادرات"
#define BANK_TOSEH					"موسسه اعتباری توسعه"
#define BANK_PARSIAN				"بانک پارسیان"
#define BANK_EGHTESAD_NOVIN			"بانک اقتصاد نوین"
#define BANK_SAMAN					"بانک سامان"
#define BANK_PASARGAD				"بانک پاسارگاد"
#define BANK_SARMAYEH				"بانک سرمایه"
#define BANK_SINA					"بانک سینا"
#define BANK_MEHR_IRAN				"قرض الحسنه مهرایران"
#define BANK_SHAHR					"بانک شهر"
#define BANK_AYANDEH				"بانک آینده"
#define BANK_GARDESHGARI			"بانک گردشگری"
#define BANK_DEY					"بانک دی"
#define BANK_IRAN_ZAMIN				"بانک ایران زمین"
#define BANK_RESALAT				"بانک قرض الحسنه رسالت"
#define BANK_KHAVAR_MIYANEH			"بانک خاورمیانه"
#define BANK_MELLAL					"موسسه مالی واعتباری ملل"
#define BANK_SHAPARAK				"شاپرک"
#define BANK_VENEZOELA				"بانک ایران و ونزوئلا"
#define BANK_TEJARAT				"بانک تجارت"
#define BANK_SEPAH					"بانک سپه"
#define BANK_ETEBARI_NOOR			"موسسه اعتباری نور"
#define BANK_KARAFARIN				"بانک کارآفرین"
#define BANK_MELAL					"موسسه ملل"
/**************************************************************************************/
void getUiMessage(int index, char* message)
{
	switch (index)
	{
		case 0: strcpy (message, "عملیات موفق"); break;
		case 1: strcpy (message, "عملیات ناموفق"); break;
		case 2: strcpy (message, "مشاهده موجودی"); break;
		case 3: strcpy (message, "خريد"); break;
		case 4: strcpy (message, "مبلغ"); break;
		case 5: strcpy (message, "ريال"); break;
		case 6: strcpy (message, "کدخطا"); break;
		case 7: strcpy (message, "خطا در راه اندازي پرينتر"); break;
		case 8: strcpy (message, "سريال"); break;
		case 9: strcpy (message, "تلفن"); break;
		case 10: strcpy (message, "ترمینال"); break;
		case 11: strcpy (message, "سريال تراکنش"); break;
		case 12: strcpy (message, "مرجع"); break;
		case 13: strcpy (message, "تاريخ"); break;
		case 14: strcpy (message, "شناسه سیمکارت"); break;
		case 15: strcpy (message, "بارگذاری"); break;
		case 16: strcpy (message, "در حال اتصال به شبکه"); break;
		case 17: strcpy (message, "خطا در اتصال به شبکه"); break;
		case 18: strcpy (message, "تنظيمات"); break;
		case 19: strcpy (message, "راه اندازي موفق تنظيمات"); break;
		case 20: strcpy (message, " ... درحال اتصال"); break;
		case 21: strcpy (message, "شنبه"); break;
		case 22: strcpy (message, "يکشنبه"); break;
		case 23: strcpy (message, "دوشنبه"); break;
		case 24: strcpy (message, "سه شنبه"); break;
		case 25: strcpy (message, "چهارشنبه"); break;
		case 26: strcpy (message, "پنجشنبه"); break;
		case 27: strcpy (message, "جمعه"); break;
		case 28: strcpy (message, "بررسی وضعیت دستگاه"); break;
		case 29: strcpy (message, "خطا"); break;
		case 30: strcpy (message, "رمز پذیرنده هستید؟"); break;
		case 31: strcpy (message, "تنظیمات رسید"); break;
		case 32: strcpy (message, "آیا مایل به چاپ"); break;
		case 33: strcpy (message, "آیا مایل به بازنشانی"); break;
		case 34: strcpy (message, "پایانه/زمان"); break;
		case 35: strcpy (message, "تسویه"); break;
		case 36: strcpy (message, " ... ارسال"); break;
		case 37: strcpy (message, " ... دریافت"); break;
		case 38: strcpy (message, "در حال چاپ"); break;
		case 39: strcpy (message, "مایل به چاپ رسيد پذيرنده هستید"); break;
		case 40: strcpy (message, "ورود رمز"); break;
		case 41: strcpy (message, "شناسه قبض"); break;
		case 42: strcpy (message, "ورود مبلغ"); break;
		case 43: strcpy (message, "شماره تلفن"); break;
		case 44: strcpy (message, "کارمزد عملیات موجودی"); break;
		case 45: strcpy (message, "کلمه عبور"); break;
		case 46: strcpy (message, "باموفقيت ذخيره شد"); break;
		case 47: strcpy (message, "بارگذاری"); break;
		case 48: strcpy (message, "پیگیری/مرجع"); break;
		case 49: strcpy (message, "سازمان قبض"); break;
		case 50: strcpy (message, "آدرس شبکه سرور"); break;
		case 51: strcpy (message, "شماره درگاه سرور"); break;
		case 52: strcpy (message, "شناسه شبکه"); break;
		case 53: strcpy (message, "قصد خروج داريد؟"); break;
		case 54: strcpy (message, "اصلاحيه"); break;
		case 55: strcpy (message, "خريدباشناسه"); break;
		case 56: strcpy (message, "پرداخت قبض"); break;
		case 57: strcpy (message, "خريد شارژ"); break;
		case 58: strcpy (message, "دستي"); break;
		case 59: strcpy (message, "بارکد"); break;
		case 60: strcpy (message, "رسيدمشتري"); break;
		case 61: strcpy (message, "رسيدپذیرنده"); break;
		case 62: strcpy (message, "فارسي"); break;
		case 63: strcpy (message, "انگليسي"); break;
		case 64: strcpy (message, "کد شارژ"); break;
		case 65: strcpy (message, "شارژمستقيم"); break;
		case 66: strcpy (message, "همراه اول"); break;
		case 67: strcpy (message, "ايرانسل"); break;
		case 68: strcpy (message, "رايتل"); break;
		case 69: strcpy (message, "خلاصه گزارش"); break;
		case 70: strcpy (message, "جمع کل"); break;
		case 71: strcpy (message, "چاپ مجدد"); break;
		case 72: strcpy (message, "مجموع صندوق"); break;
		case 73: strcpy (message, "گزارشات"); break;
		case 74: strcpy (message, "تغيير رمز پذيرنده"); break;
		case 75: strcpy (message, "انتخاب سیم کارت"); break;
		case 76: strcpy (message, "تنظيمات ترمینال"); break;
		case 77: strcpy (message, "تنظيمات ارتباط"); break;
		case 78: strcpy (message, "آدرس و پورت"); break;
		case 79: strcpy (message, "رمز سرپرست"); break;
		case 80: strcpy (message, "خروج"); break;
		case 81: strcpy (message, "نام"); break;
		case 82: strcpy (message, "نام کاربري"); break;
		case 83: strcpy (message, "کلمه عبور"); break;
		case 84: strcpy (message, "از تاريخ"); break;
		case 85: strcpy (message, "تا تاريخ"); break;
		case 86: strcpy (message, "تعداد"); break;
		case 87: strcpy (message, "جمع کل"); break;
		case 88: strcpy (message, "چاپ مرجع"); break;
		case 89: strcpy (message, "ورود شماره مرجع"); break;
		case 90: strcpy (message, "شناسه پرداخت"); break;
		case 91: strcpy (message, "تاليا"); break;
		case 92: strcpy (message, "تنظيمات سوييچ"); break;
		case 93: strcpy (message, "شيفت کاري"); break;
		case 94: strcpy (message, "ريزتراکنش"); break;
		case 95: strcpy (message, "گزارش ريزتراکنش"); break;
		case 96: strcpy (message, "چاپ"); break;
		case 97: strcpy (message, "خطادر بارگذاري تنظيمات"); break;
		case 98: strcpy (message, "رمزفعلي"); break;
		case 99: strcpy (message, "رمزجديد"); break;
		case 100: strcpy (message, "تکراررمزجديد"); break;
		case 101: strcpy (message, "رمزواردشده باتکرارمطابقت ندارد"); break;
		case 102: strcpy (message, "رمز نامعتبر است"); break;
		case 103: strcpy (message, "عمليات لغو شد"); break;
		case 104: strcpy (message, "مشتري"); break;
		case 105: strcpy (message, "پذیرنده"); break;
		case 106: strcpy (message, "بستر ارتباطی"); break;
		case 107: strcpy (message, "کشيدن کارت"); break;
		case 108: strcpy (message, "ورود رمز الزاما توسط مشتري"); break;
		case 109: strcpy (message, "تغيير رمز"); break;
		case 110: strcpy (message, "آب"); break;
		case 111: strcpy (message, "برق"); break;
		case 112: strcpy (message, "گاز"); break;
		case 113: strcpy (message, "تلفن"); break;
		case 114: strcpy (message, "تلفن همراه"); break;
		case 115: strcpy (message, "شهرداري"); break;
		case 116: strcpy (message, "نامعتبر"); break;
		case 117: strcpy (message, "نوع قبض"); break;
		case 118: strcpy (message, "قبض نامعتبر"); break;
		case 119: strcpy (message, "مبلغ قبض"); break;
		case 120: strcpy (message, "ارسال تراکنش ..."); break;
		case 121: strcpy (message, "ارسال تسويه ..."); break;
		case 122: strcpy (message, "سريال شارژ"); break;
		case 123: strcpy (message, "رمز شارژ"); break;
		case 124: strcpy (message, "جستجو"); break;
		case 125: strcpy (message, "جستجو نتيجه اي نداشت"); break;
		case 126: strcpy (message, "ارتباط"); break;
		case 127: strcpy (message, "اشکال در ارتباط"); break;
		case 128: strcpy (message, "PIN"); break;
		case 129: strcpy (message, "بروزرساني پيکربندي"); break;
		case 130: strcpy (message, "تبادل کلید"); break;
		case 131: strcpy (message, "منو"); break;
		case 132: strcpy (message, "شناسه خريد"); break;
		case 133: strcpy (message, "چاپگر"); break;
		case 134: strcpy (message, "خطا در وضعیت چاپگر"); break;
		case 135: strcpy (message, "بازنشاني رمز پذيرنده"); break;
		case 136: strcpy (message, "نوع ارتباط"); break;
		case 137: strcpy (message, "مديريت"); break;
		case 138: strcpy (message, "حذف تسويه"); break;
		case 139: strcpy (message, "WiFi رمز"); break;
		case 140: strcpy (message, "تغيير نوع ارتباط"); break;
		case 141: strcpy (message, "نوع ارتباط تغيير کند؟"); break;
		case 142: strcpy (message, "جستجوي نقاط اتصال"); break;
		case 143: strcpy (message, "مد کاري"); break;
		case 144: strcpy (message, "قبض"); break;
		case 145: strcpy (message, "پروژه های خاص"); break;
		case 146: strcpy (message, "پیگیری"); break;
		case 147: strcpy (message, "زمان"); break;
		case 148: strcpy (message, "بانک"); break;
		case 149: strcpy (message, "اصلاحيه"); break;
		case 150: strcpy (message, "بررسي ارتباط با سرور"); break;
		case 151: strcpy (message, "حذف تراکنشها"); break;
		case 152: strcpy (message, "تراکنشها حذف شود"); break;
		case 153: strcpy (message, "دريافت اطلاعات"); break;
		case 154: strcpy (message, "بروزرساني پيکربندي"); break;
		case 155: strcpy (message, "رمز پذیرنده"); break;
		case 156: strcpy (message, "راه اندازي مجدد ارتباط"); break;
		case 157: strcpy (message, "گزارش"); break;
		case 158: strcpy (message, "استعلام قبض"); break;
		case 159: strcpy (message, "چاپ تنظيمات"); break;
		case 160: strcpy (message, "فروش شارژ"); break;
		case 161: strcpy (message, "موجودي شارژ"); break;
		case 162: strcpy (message, "امنيت"); break;
		case 163: strcpy (message, "بازديد"); break;
		case 164: strcpy (message, "بارگذاري"); break;
		case 165: strcpy (message, "دريافت کليد"); break;
		case 166: strcpy (message, "پايانه"); break;
		case 167: strcpy (message, "دريافت اطلاعات پذيرنده"); break;
		case 168: strcpy (message, "تنظیمات رسید"); break;
		case 169: strcpy (message, "حذف گزارشات"); break;
		case 170: strcpy (message, "به روزرساني تنظيمات"); break;
		case 171: strcpy (message, "پيکربندي بروزرساني"); break;
		case 172: strcpy (message, "تنظيم ساعت"); break;
		case 173: strcpy (message, "فعال"); break;
		case 174: strcpy (message, "غيرفعال"); break;
		case 175: strcpy (message, "بارگذاري رمز"); break;
		case 176: strcpy (message, "اشکال در انجام عمليات"); break;
		case 177: strcpy (message, "رمز سرپرست"); break;
		case 178: strcpy (message, "آخرين تراکنش"); break;
		case 179: strcpy (message, "پيگيري"); break;
		case 180: strcpy (message, "ساير گزارشات"); break;
		case 181: strcpy (message, "سريال"); break;
		case 182: strcpy (message, "نسخه"); break;
		case 183: strcpy (message, "خدمات پرداخت"); break;
		case 184: strcpy (message, "ازساعت"); break;
		case 185: strcpy (message, "تاساعت"); break;
		case 186: strcpy (message, "کد شناسایی موسسه"); break;
		case 187: strcpy (message, "گزارش شیفت"); break;
		case 188: strcpy (message, "بستن شیفت"); break;
		case 189: strcpy (message, "نمایش شیفت جاری"); break;
		case 190: strcpy (message, "شارژ"); break;
		case 191: strcpy (message, "شارژ تعدادي"); break;
		case 192: strcpy (message, "شارژ مستقيم"); break;
		case 193: strcpy (message, "مجموع صندوق"); break;
		case 194: strcpy (message, "ابتدا شیفت را فعال نمایید"); break;
		case 195: strcpy (message, "اطلاعات پذیرنده"); break;
		case 196: strcpy (message, "سرپرست"); break;
		case 197: strcpy (message, "کلیدگذاری"); break;
		case 198: strcpy (message, "پشتیبان"); break;
		case 199: strcpy (message, "با موفقيت انجام شد"); break;
		case 200: strcpy (message, "دريافت اطلاعات ..."); break;
		case 201: strcpy (message, "موجودي شارژ خالي است"); break;
		case 202: strcpy (message, "لطفا منتظر بمانيد"); break;
		case 203: strcpy (message, "ذخیره انرژی"); break;
		case 204: strcpy (message, "تاریخ انتشار"); break;
		case 205: strcpy (message, "وایفای"); break;
		case 206: strcpy (message, "سيم کارت"); break;
		case 207: strcpy (message, "به روزرساني"); break;
		case 208: strcpy (message, "پیکربندی"); break;
		case 209: strcpy (message, "منتظر بمانيد..."); break;
		case 210: strcpy (message, "مشکل در خواندن کارت هوشمند"); break;
		case 211: strcpy (message, "تنظيمات تراکنش"); break;
		case 212: strcpy (message, "تنظيمات tms"); break;
		case 213: strcpy (message, "صدا"); break;		
		case 214: strcpy (message, "رمز پشتیبان"); break;
		case 215: strcpy (message, "خاموش کردن"); break;
		case 216: strcpy (message, "مبلغ ثابت"); break;
		case 217: strcpy (message, "سقف مبلغ"); break;
		case 218: strcpy (message, "خرید مستقیم"); break;
		case 219: strcpy (message, "فعالسازي منوها"); break;
		case 220: strcpy (message, "باز نشانی رمز پذیرنده"); break;
		case 221: strcpy (message, "به روزرساني اپلیکیشن"); break;
		case 222: strcpy (message, "گزارش ريزتراکنش"); break;
		case 223: strcpy (message, "گزارش جامع"); break;
		case 224: strcpy (message, "تراکنشي يافت نشد"); break;
		case 225: strcpy (message, "تنظيمات و تراکنشها پاک شود؟"); break;
		case 226: strcpy (message, "با موفقيت غيرفعال شد"); break;
		case 227: strcpy (message, "آيا دستگاه خاموش شود؟"); break;
		case 228: strcpy (message, "تنظيمات پيش فرض"); break;
		case 229: strcpy (message, "اعتبارسنجی"); break;
		case 230: strcpy (message, "قبض"); break;
		case 231: strcpy (message, "شارژ"); break;
		case 232: strcpy (message, "*140*#رمزشارژ#"); break;
		case 233: strcpy (message, "*141*رمزشارژ#"); break;
		case 234: strcpy (message, "*141*رمزشارژ#"); break;
		case 235: strcpy (message, "نحوه شارژ"); break;
		case 236: strcpy (message, "*140*رمز شارژ#"); break;
		case 237: strcpy (message, "رسيدمجدد"); break;
		case 238: strcpy (message, "انتخاب سرویس"); break;
		case 239: strcpy (message, "مشخصات شبکه"); break;
		case 240: strcpy (message, "نقاط اتصال"); break;
		case 241: strcpy (message, "کد فعالسازي"); break;
		case 242: strcpy (message, "کارت کليد را وارد نماييد"); break;
		case 243: strcpy (message, "تنظيمات کارخانه"); break;
		case 244: strcpy (message, "برگشت به تنظيمات کارخانه"); break;
		case 245: strcpy (message, "کاغذ رول تمام شده است"); break;
		case 246: strcpy (message, "مايل به تعويض کاغذ مي باشيد"); break;
		case 247: strcpy (message, "  تعويض کاغذ "); break;
		case 248: strcpy (message, "وایفای"); break;
		case 249: strcpy (message, "بدون سيم کارت"); break;
		case 250: strcpy (message, "سیم کارت اول"); break;
		case 251: strcpy (message, ")بيشتر از 5 ثانیه("); break;
		case 252: strcpy (message, "چک کردن تراکنشها"); break;
		case 253: strcpy (message, "نسخه سيستم عامل"); break;
		case 254: strcpy (message, ")بيشتر از 20 دقيقه("); break;
		case 255: strcpy (message, "در انتظار قرار دادن کاغذ ..."); break;
		case 256: strcpy (message, "در حال اتصال  وايرلس"); break;
		case 257: strcpy (message, "در حال اتصال به شبکه"); break;
		case 258: strcpy (message, "در حال اتصال ،لطفامنتظربمانيد"); break;
		case 259: strcpy (message, "در حال دريافت ،لطفامنتظربمانيد"); break;
		case 260: strcpy (message, "زمان رسید دوم"); break;
		case 261: strcpy (message, "شارژ باتري"); break;
		case 262: strcpy (message, "شارژ باتري پايين است"); break;
		case 263: strcpy (message, "دستگاه را به منبع شارژ"); break;
		case 264: strcpy (message, "به شدت پايين است"); break;
		case 265: strcpy (message, "دستگاه خاموش خواهد شد"); break;
		case 266: strcpy (message, "در حال خواندن کارت"); break;
		case 267: strcpy (message, "در حال بروزرساني کليد"); break;
		case 268: strcpy (message, "بررسي کليد مستر با خطا مواجه شد"); break;
		case 269: strcpy (message, "در حال بارگذاری"); break;
		case 270: strcpy (message, "به روزرساني"); break;
		case 271: strcpy (message, "دستگاه بايد بروزرساني گردد"); break;
		case 272: strcpy (message, "پين کارت را وارد نمایید"); break;
		case 273: strcpy (message, "دستگاه بايد بروزرساني گردد"); break;
		case 274: strcpy (message, "انتخاب شماره حساب"); break;
		case 275: strcpy (message, "مانده قابل برداشت"); break;
		case 276: strcpy (message, "مانده  واقعي"); break;
		case 277: strcpy (message, "شبکه سرور"); break;
		case 278: strcpy (message, "درگاه"); break;
		case 279: strcpy (message, "لطفا کارت بکشید"); break;
		case 280: strcpy (message, "راه اندازی مجدد ترمینال"); break;
		case 281: strcpy (message, "ایجاد شیفت"); break;
		case 282: strcpy (message, "کدمالیاتی"); break;
		case 283: strcpy (message, "شرح بسته"); break;
		case 284: strcpy (message, "پیکربندی بانکی"); break;
		case 285: strcpy (message, "پيکربندي کلي"); break;
		case 286: strcpy (message, "گزارش پيکربندي"); break;
		case 287: strcpy (message, "پيکربندي پيش فرض"); break;
		case 288: strcpy (message, "راه اندازي اوليه"); break;
		case 289: strcpy (message, "تاریخ گزارش مطابقت ندارد"); break;
		case 290: strcpy (message, "تسویه با مرکز"); break;
		case 291: strcpy (message, "باز نشانی رمز"); break;
		case 292: strcpy (message, "رمز ترمينال مسدود شده است"); break;
		case 293: strcpy (message, "پایانه قابل تغییر نیست"); break;
		case 294: strcpy (message, "پذیرنده قابل تغییر نیست"); break;
		case 295: strcpy (message, "پیکربندی پیش فرض انجام دهید"); break;
		case 296: strcpy (message, "تراکنش کارگزاری"); break;
		case 297: strcpy (message, "رمز کارگزاری"); break;
		case 298: strcpy (message, " شرکت سوم "); break;
		case 299: strcpy (message, "لطفا برنامه را دوباره نصب نمایید"); break;
		case 300: strcpy (message, "نسخه نامعتبر"); break;
		case 301: strcpy (message, "چاپ رسيد پذيرنده"); break;
		case 302: strcpy (message, "گزارش سرجمع"); break;
		case 303: strcpy (message, "براساس مرجع"); break;
		case 304: strcpy (message, "براساس پیگیری"); break;
		case 305: strcpy (message, "ابتدا پیکربندی نمایید"); break;
		case 306: strcpy (message, "ابتدا دريافت کليد نمایید"); break;
		case 307: strcpy (message, "تراکنشی یافت نشد"); break;
		case 308: strcpy (message, "هنوز پیاده سازی نشده است"); break;
		case 309: strcpy (message, "رمزدريافت شده از اپراتور"); break;
		case 310: strcpy (message, "پيش فرض"); break;
		case 311: strcpy (message, "سرور بروزرسانی"); break;
		case 312: strcpy (message, "درگاه سرور بروزرسانی"); break;
		case 313: strcpy (message, "درحال خاموش شدن"); break;
		case 314: strcpy (message, "نسخه سیستم"); break;
		case 315: strcpy (message, "خطا در انجام تراکنش"); break;
		case 316: strcpy (message, "تعداد شارژمستیم"); break;
		case 317: strcpy (message, "سرجمع شارژمستقیم"); break;
		case 318: strcpy (message, "تعداد کل"); break;
		case 319: strcpy (message, "مجموع کل"); break;
		case 320: strcpy (message, "رمز ترمینال غیرفعال شد"); break;
		case 321: strcpy (message, "چاپ خودکار رسيد"); break;
		case 322: strcpy (message, "مدل چاپ"); break;
		case 323: strcpy (message, "با موفقيت فعال شد"); break;
		case 324: strcpy (message, "با موفقيت غيرفعال شد"); break;
		case 325: strcpy (message, "پس زمینه مشکی"); break;
		case 326: strcpy (message, "پس زمینه سفید"); break;
		case 327: strcpy (message, "تنظیمات رسید"); break;
		case 328: strcpy (message, "ورود زمان بهینه مصرف انرژی"); break;
		case 329: strcpy (message, "ماليات"); break;
		case 330: strcpy (message, "راهنمايي رانندگي"); break;
		case 331: strcpy (message, "خدمات عمومی"); break;
		case 332: strcpy (message, "تنظیمات صدا"); break;
		case 333: strcpy (message, "راهنمای صوتی فارسی"); break;
		case 334: strcpy (message, "تراکنش نامعتبر"); break;
		case 335: strcpy (message, "ورود دستی شناسه"); break;
		case 336: strcpy (message, "بارکد خطی"); break;
		case 337: strcpy (message, "تنظیم بلندی صدا"); break;
		case 338: strcpy (message, "حداقل مبلغ چاپ خودکار"); break;
		case 339: strcpy (message, "خرید بسته اینترنتی"); break;
		case 340: strcpy (message, "بسته ای موجود نمی باشد"); break;
		case 341: strcpy (message, "بررسی وضعیت دستگاه"); break;
		case 342: strcpy (message, "سرجمع بسته اینترنتی"); break;
		case 343: strcpy (message, "کلیدها KCV"); break;
		case 344: strcpy (message, "شیفت فعالی یافت نشد"); break;
		case 345: strcpy (message, "شیفت در حال اجرا می باشد"); break;
		case 346: strcpy (message, "انتخاب شیفت"); break;
		case 347: strcpy (message, "شیفت موردنظر یافت نشد"); break;
		case 348: strcpy (message, "پایانه به روز است"); break;
		case 349: strcpy (message, "مشکل در دریافت فایل"); break;
		case 350: strcpy (message, "تمهیدات امنیتی نقض گردیده"); break;
		case 351: strcpy (message, "امضا مشتری"); break;
		case 352: strcpy (message, "راه اندازی مجدد دستگاه"); break;
		case 353: strcpy (message, "پرداخت نوین"); break;
		case 354: strcpy (message, "پاسارگاد"); break;
		case 355: strcpy (message, "بسته سی روزه"); break;
		case 356: strcpy (message, "گیگ"); break;
		case 357: strcpy (message, "پیکربندی اول"); break;
		case 358: strcpy (message, "اعتباری"); break;
		case 359: strcpy (message, "دائمی"); break;
		case 360: strcpy (message, "نوع بسته"); break;
		case 361: strcpy (message, "تغییر نوع ارتباط با خطا مواجه شد"); break;
		case 362: strcpy (message, "نور صفحه"); break;
		case 363: strcpy (message, "بارکد دوبعدی"); break;
		case 364: strcpy (message, "داده ورودی نامعتبر"); break;
		case 365: strcpy (message, "تنظیمات SOP-CP"); break;
		case 366: strcpy (message, "شبکه بروزرسانی"); break;
		case 367: strcpy (message, "درگاه بروزرسانی"); break;
		case 368: strcpy (message, "تراکنش کامل نشده"); break;
		case 369: strcpy (message, "کد کارتخوان"); break;
		case 370: strcpy (message, "وضعیت SSL"); break;
		case 371: strcpy (message, "نام فروشگاه"); break;
		case 372: strcpy (message, "از تاريخ و ساعت"); break;
		case 373: strcpy (message, "تا تاريخ و ساعت"); break;
		case 374: strcpy (message, "بروزرسانی"); break;
		case 375: strcpy (message, "بازه ذخیره انرژی"); break;
		case 376: strcpy (message, "بازه خاموشی"); break;
		case 377: strcpy (message, "ورود زمان خاموشی"); break;
		case 378: strcpy (message, "لطفا نسبت به دریافت رسید"); break;
		case 379: strcpy (message, "پذیرنده اقدام نمایید"); break;
		case 380: strcpy (message, "WiFi"); break;
		case 381: strcpy (message, "هشدار"); break;
		case 382: strcpy (message, "متصل نماييد"); break;
		case 383: strcpy (message, "ورود بازه ذخیره انرژی"); break;
		case 384: strcpy (message, "کارت کليد دوم را بگذارید"); break;
		case 385: strcpy (message, "اپراتور"); break;
		case 386: strcpy (message, "شاتل"); break;
		case 387: strcpy (message, "از تاريخ/ساعت"); break;
		case 388: strcpy (message, "تا تاريخ/ساعت"); break;
		case 389: strcpy (message, "همه تراکنشها"); break;
		case 390: strcpy (message, "پیگیری       ساعت"); break;
		case 391: strcpy (message, "تراکنش      مبلغ به ریال"); break;


		case 392: strcpy (message, "اول"); break;
		case 393: strcpy (message, "دوم"); break;
		case 394: strcpy (message, "سوم"); break;
		case 395: strcpy (message, "چهارم"); break;
		case 396: strcpy (message, "پنجم"); break;
		case 397: strcpy (message, "ششم"); break;
		case 398: strcpy (message, "هفتم"); break;
		case 499: strcpy (message, "هشتم"); break;
		case 400: strcpy (message, "نهم"); break;
		case 401: strcpy (message, "دهم"); break;


		case 402: strcpy (message, "ورود مبلغ"); break;
		case 403: strcpy (message, "لیست قیمت"); break;
		case 404: strcpy (message, "ثابت با ضریب"); break;
		case 405: strcpy (message, "تعداد را وارد نمایید"); break;
		case 406: strcpy (message, "اصلاحیه انجام شده است"); break;

		case 407: strcpy (message, "اطلاعات پذیرنده"); break;
		case 408: strcpy (message, "شیفت جاری"); break;
		case 409: strcpy (message, "شماره شیفت"); break;
		case 410: strcpy (message, "زمان شروع"); break;
		case 411: strcpy (message, "زمان پایان"); break;
		case 412: strcpy (message, "شیفت جاری بسته شود؟"); break;
		case 413: strcpy (message, "شیفت با موفقیت بسته شد"); break;
		case 414: strcpy (message, "شیفت غیرفعال است"); break;
		case 415: strcpy (message, "نوع تراکنش - تعداد"); break;
		case 416: strcpy (message, "مبلغ"); break;

		case 417: strcpy (message, "ورود رمز یکبار مصرف"); break;

		case 418: strcpy (message, "کلیدگذاری - مرحله اول"); break;
		case 419: strcpy (message, "کلیدگذاری - مرحله دوم"); break;
		case 420: strcpy (message, "کلیدگذاری - مرحله سوم"); break;
		case 421: strcpy (message, "درحال انجام عملیات"); break;

		case 422: strcpy (message, "درحال اتصال به وایفای"); break;
		case 423: strcpy (message, "آدرس"); break;
		case 424: strcpy (message, "WiFi جستجوی"); break;

		case 425: strcpy (message, "درصورت بروز هرگونه مشکل در "); break;
		case 426: strcpy (message, "شارژ سیم کارت و کسروجه باشماره"); break;
		case 427: 
			strcpy (message, "تلفن 48006-021 تماس حاصل نمائید"); break;
		case 428: strcpy (message, "درصورت کسروجه ازحساب شمامبلغ مذکور"); break;
		case 429: strcpy (message, "طی72ساعت به شماعودت خواهد شد.درغير"); break;
		case 430: 
			strcpy (message, "اينصورت باشماره48006-021 تماس بگيريد");break;

		case 431: strcpy (message, "تعویض ترمینال"); break;
		case 432: strcpy (message, "آدرس سرور تعویض ترمینال"); break;
		case 433: strcpy (message, "درگاه سرور تعویض ترمینال"); break;
		case 434: strcpy (message, "سرور تعویض ترمینال"); break;
		case 435: strcpy (message, "همه"); break;
		
		case 436: strcpy (message, "مدیر"); break;
		case 437: strcpy (message, "تنظيمات شبکه"); break;
		case 438: strcpy (message, "باز نشانی رمز پذیرنده"); break;
		case 439: strcpy (message, "حذف تاییدیه/اصلاحیه"); break;
		case 440: strcpy (message, "بروزرسانی حساب ها انجام شد"); break;
		case 441: strcpy (message, "حساب تسویه"); break;
		case 442: strcpy (message, "مبلغ با احتساب تخفیف"); break;
		case 443: strcpy (message, "مدیریت فایل"); break;
		case 444: strcpy (message, "سیم کارت دوم"); break;
		case 445: strcpy (message, "کلید مستر"); break;
		case 446: strcpy (message, "کلید مک"); break;
		case 447: strcpy (message, "کلید پین"); break;
		case 448: strcpy (message, "کلید دیتا"); break;
		case 449: strcpy (message, "کلمه عبور واردشده مجاز نیست"); break;
		case 450: strcpy (message, "تنظيم پايانه"); break;
		case 451: strcpy (message, "تنظيم ارتباط"); break;
		case 452: strcpy (message, "تنظيمات شبکه سرور"); break;
		case 453: strcpy (message, "رزرو شارژ"); break;
		case 454: strcpy (message, "استعلام کد شارژ"); break;
		case 455: strcpy (message, "بازنشاني رمز"); break;
		case 456: strcpy (message, "مشخصات سخت افزار"); break;
		case 457: strcpy (message, "تعویض پایانه"); break;
		case 458: strcpy (message, "کلیدها KCV چاپ"); break;
		case 459: strcpy (message, "تنظیم خريد شارژ"); break;
		case 460: strcpy (message, "تنظیم پرداخت قبض"); break;
		case 461: strcpy (message, "تنظيمات PCPOS"); break;
		case 462: strcpy (message, "خريد شناسه دار"); break;
		case 463: strcpy (message, "مشخصات پايانه"); break;
		case 464: strcpy (message, "شماره پايانه"); break;
		case 465: strcpy (message, "شماره پذیرنده"); break;
		case 466: strcpy (message, "دریافت کلید با موفقیت انجام شد"); break;
		case 467: strcpy (message, "شارژ آنی"); break;
		case 468: strcpy (message, "کد شارژ"); break;
		case 469: strcpy (message, "مشاهده موجودي"); break;
		case 470: strcpy (message, "تنظیم پرداخت قبض"); break;
		case 471: strcpy (message, "قبض معمولی"); break;
		case 472: strcpy (message, "قبض دو مرحله ای"); break;
		case 473: strcpy (message, "شناسه خريد پیش فرض"); break;
		case 474: strcpy (message, "تراکنش دلخواه"); break;
		// case 475: strcpy (message, "خلاصه گزارش"); break;
		case 475: strcpy (message, "\xd8\xae\xd9\x84\xd8\xa7\xd8\xb5\xd9\x87\x20\xda\xaf\xd8\xb2\xd8\xa7\xd8\xb1\xd8\xb4"); break;
		case 476: strcpy (message, "نمایش اطلاعات شیفت"); break;
		case 477: strcpy (message, "تخلیه حافظه شیفت"); break;
		case 478: strcpy (message, "اطلاعات شیفت حذف گردد؟"); break;
		case 479: strcpy (message, "مانده موجودي"); break;
		case 480: strcpy (message, "تراکنش            مبلغ به ریال"); break;
		case 481: strcpy (message, "پیگیری       ساعت"); break;
		case 482: strcpy (message, "نوع شارژ"); break;		
		case 483: strcpy (message, "شگفت انگیز"); break;
		case 484: strcpy (message, "شورانگیز"); break;
		case 485: strcpy (message, "مدل دستگاه"); break;
		case 486: strcpy (message, "نسخه بوت"); break;
		case 487: strcpy (message, "نسخه هسته"); break;
		case 488: strcpy (message, "کف مبلغ رعایت نشده است"); break;
		case 489: strcpy (message, "سقف مبلغ رعایت نشده است"); break;
		case 490: strcpy (message, "فعالسازي شیفت"); break;
		case 491: strcpy (message, "جهت دریافت رمز،ده رقم آخرسریال واردشود"); break;

		case 492: strcpy (message, "وضعیت صفحه لمسی"); break;
		case 493: strcpy (message, "بروزرسانی زمان و تاریخ"); break;

		case 494: strcpy (message, "بروزرسانی با موفقیت انجام شد"); break;
		case 495: strcpy (message, "خطا در بروزرسانی"); break;


	    case 496: strcpy (message, "نسخه ای یافت نشد"); break;
		case 497: strcpy (message, "بررسی حافظه"); break;
		case 498: strcpy (message, "آماده سازی برای دانلود"); break;

		case 500: strcpy (message, "TMS"); break;
		case 501: strcpy (message, "در حال دریافت اطلاعات"); break;

		case 502: strcpy (message, "روشنایی"); break;

		case 503: strcpy (message, "خرید کهربا"); break;
		case 504: strcpy (message, "موجودی کهربا"); break;
		case 505: strcpy (message, "کارت"); break;

		case 506: strcpy (message, "TMS"); break;

		case 507: strcpy (message, "فارا"); break;

		case 508: strcpy (message, "خواروبار"); break; // Groceries
		case 509: strcpy (message, "لبنیاتی"); break; // Dairies
		case 510: strcpy (message, "پروتئین"); break; // Protein

		case 511: strcpy (message, "حبوبات"); break; // Legumes
		case 512: strcpy (message, "پنیر"); break; // Cheese
		case 513: strcpy (message, "تخم مرغ"); break; // Egg
		case 514: strcpy (message, "شیر"); break; // Milk
		case 515: strcpy (message, "روغن"); break; // Oil
		case 516: strcpy (message, "برنج"); break; // Rice
		case 517: strcpy (message, "قندوشکر"); break; // Sugar
		case 518: strcpy (message, "ماست"); break; // Yogurt
		case 519: strcpy (message, "ماکارانی"); break; // Pasta

		case 520: strcpy (message, "گوشت قرمز"); break; // RedMeat
		case 521: strcpy (message, "گوشت سفید"); break; // Chicken
		case 522: strcpy (message, "مبلغ کل"); break;

		case 523: strcpy (message, "اصناف"); break; // Guilds
		case 524: strcpy (message, "کالابرگ"); break; // Coupon
		case 525: strcpy (message, "مقدار(گرم)/تعداد"); break;

		case 526: strcpy (message, "برگشت اعتبار"); break;
		case 527: strcpy (message, "مبلغ اعتبار"); break;
		case 528: strcpy (message, "استعلام اعتبار"); break;
		case 529: strcpy (message, "خرید کالابرگ"); break;

		case 530: strcpy (message, "پرداختی از کالابرگ"); break; // From Coupon
		case 531: strcpy (message, "پرداختی از کارت"); break; // From Card
		case 532: strcpy (message, "کد پیگیری کالابرگ"); break; // Fara Trace

		case 533: strcpy (message, "مایل به انتخاب کالای دیگری هستید؟"); break;

		case 534: strcpy (message, "مبلغ ثابت"); break;
		case 535: strcpy (message, "سقف مبلغ"); break;
		case 536: strcpy (message, "خرید مستقیم"); break;
		case 537: strcpy (message, "فعالسازي منوها"); break;

		case 538: strcpy (message, "ورود مبلغ"); break;
		case 539: strcpy (message, "لیست قیمت"); break;
		case 540: strcpy (message, "ثابت با ضریب"); break;
		case 541: strcpy (message, "تعداد را وارد نمایید"); break;

		case 542: strcpy (message, "اول"); break;
		case 543: strcpy (message, "دوم"); break;
		case 544: strcpy (message, "سوم"); break;
		case 545: strcpy (message, "چهارم"); break;
		case 546: strcpy (message, "پنجم"); break;
		case 547: strcpy (message, "ششم"); break;
		case 548: strcpy (message, "هفتم"); break;
		case 549: strcpy (message, "هشتم"); break;
		case 550: strcpy (message, "نهم"); break;
		case 551: strcpy (message, "دهم"); break;

		case 552: strcpy (message, "کف مبلغ رعایت نشده است"); break;
		case 553: strcpy (message, "سقف مبلغ رعایت نشده است"); break;

		case 554: strcpy (message, "رمز پذیرنده هستید؟"); break;
		case 555: strcpy (message, "مانده  موجودی"); break;

		case 600: strcpy (message, "فارا"); break;

		case 601: strcpy (message, "خواروبار"); break; // Groceries
		case 602: strcpy (message, "لبنیاتی"); break; // Dairies
		case 603: strcpy (message, "پروتئین"); break; // Protein

		case 604: strcpy (message, "حبوبات"); break; // Legumes
		case 605: strcpy (message, "پنیر"); break; // Cheese
		case 606: strcpy (message, "تخم مرغ"); break; // Egg
		case 607: strcpy (message, "شیر"); break; // Milk
		case 608: strcpy (message, "روغن"); break; // Oil
		case 609: strcpy (message, "برنج"); break; // Rice
		case 610: strcpy (message, "قندوشکر"); break; // Sugar
		case 611: strcpy (message, "ماست"); break; // Yogurt
		case 612: strcpy (message, "ماکارانی"); break; // Pasta

		case 613: strcpy (message, "گوشت قرمز"); break; // RedMeat
		case 614: strcpy (message, "گوشت سفید"); break; // Chicken
		case 615: strcpy (message, "مبلغ کل"); break;

		case 616: strcpy (message, "اصناف"); break; // Guilds
		case 617: strcpy (message, "کالابرگ"); break; // Coupon
		case 618: strcpy (message, "مقدار(گرم)/تعداد"); break;

		case 619: strcpy (message, "برگشت اعتبار"); break;
		case 620: strcpy (message, "مبلغ اعتبار"); break;
		case 621: strcpy (message, "استعلام اعتبار"); break;
		case 622: strcpy (message, "خرید کالابرگی"); break;

		case 623: strcpy (message, "پرداختی از کالابرگ"); break; // From Coupon
		case 624: strcpy (message, "پرداختی از کارت"); break; // From Card
		case 625: strcpy (message, "کد پیگیری کالابرگ"); break; // Fara Trace

		case 626: strcpy (message, "مایل به انتخاب کالای دیگری هستید؟"); break;

		case 627: strcpy (message, "سایر"); break;
		case 628: strcpy (message, "آیا مبلغ مورد تایید است؟"); break;

		case 629: strcpy (message, "قابل پرداخت"); break;

		case 630: strcpy (message, "  مبلغ به ریال پیگیری تاریخ"); break;

		case 631: strcpy (message, "گزارش روزانه"); break;

		case 632: strcpy(message, "تراکنش");break;

		case 640: strcpy (message, "میوه و تره بار"); break; // Fruit
		case 641: strcpy(message, "میوه،صیفی جات");break;
		case 642: strcpy(message, "سبزی،سیب زمینی،پیاز");break;
		case 666: strcpy (message, "reset pna @ 1403-11-01"); break;

		case 894: strcpy (message, "بروزرسانی با موفقیت انجام شد"); break;
		case 895: strcpy (message, "خطا در بروزرسانی"); break;
	    case 896: strcpy (message, "نسخه ای یافت نشد"); break;
		case 897: strcpy (message, "بررسی حافظه"); break;
		case 898: strcpy (message, "آماده سازی برای دانلود"); break;
		case 900: strcpy (message, "TMS"); break;
		case 901: strcpy (message, "در حال دریافت اطلاعات"); break;
        case 999: strcpy (message, "بررسی نسخه"); break;
		
		default:	break;
	}
}
void getResponseCode (int index, char* message)
{
	switch (index)
	{
		case 0: strcpy (message, "عملیات موفق"); break;
		case 1: strcpy (message, "لغوشده توسط صادرکننده"); break;
		case 2: strcpy (message, "از قبل اصلاح خورده است"); break;
		case 3: strcpy (message, "پذیرنده کارت نامعتبر"); break;
		case 4: strcpy (message, "کارت مسدود شده است"); break;
		case 5: strcpy (message, "تراکنش لغو شده"); break;
		case 6: strcpy (message, "خطايي رخ داده"); break;
		case 9: strcpy (message, "مشغول بودن سیستم"); break;
		case 12: strcpy (message, "تراکنش نامعتبر"); break;
		case 13: strcpy (message, "مبلغ نادرست"); break;
		case 14: strcpy (message, "شماره کارت ناشناخته"); break;
		case 15: strcpy (message, "صادرکننده نامعتبر"); break;
		case 19: strcpy (message, "ورود مجدد تراکنش"); break;
		case 23: strcpy (message, "تراکنش نامعتبر پذيرنده"); break;
		case 25: strcpy (message, "داده ای یافت نشد"); break;
		case 30: strcpy (message, "قالب پیام نامعتبر"); break;
		case 31: strcpy (message, "پذیرنده کارت نامعتبر"); break;
		case 33: strcpy (message, "انقضای کارت"); break;
		case 34: strcpy (message, "عدم تایید"); break;
		case 36: strcpy (message, "کارت محدود شده"); break;
		case 38: strcpy (message, "ورودرمزازحدمجازگذشته"); break;
		case 39: strcpy (message, "حساب کارت نامشخص"); break;
		case 40: strcpy (message, "سرويس نامعتبر"); break;
		case 41: strcpy (message, "کارت مفقود یا مسدود موقت"); break;
		case 42: strcpy (message, "حسابي به کارت متصل نيست"); break;
		case 43: strcpy (message, "کارت مسدود است"); break;
		case 44: strcpy (message, "حساب سرمايه گذاري به کارت متصل نيست"); break;
		case 48: strcpy (message, "قبض تکراری"); break;
		case 51: strcpy (message, "عدم موجودی کافی"); break;
		case 52: strcpy (message, "حسابي به کارت متصل نيست"); break;
		case 53: strcpy (message, "حساب ذخيره به کارت متصل نيست"); break;
		case 54: strcpy (message, "کارت نامعتبر است"); break;
		case 55: strcpy (message, "رمز نامعتبر است"); break;
		case 56: strcpy (message, "کارت نامعتبر"); break;
		case 57: strcpy (message, "تراکنش غیر مجاز کارت"); break;
		case 58: strcpy (message, "تراکنش غیر مجاز ترمینال"); break;
		case 59: strcpy (message, "کارت مظنون به تقلب"); break;
		case 61: strcpy (message, "مبلغ بیش از حد مجاز"); break;
		case 62: strcpy (message, "کارت محدود شده"); break;
		case 63: strcpy (message, "تمهیدات امنیتی نقض گردیده"); break;
		case 64: strcpy (message, "ميلغ تراکنش اصلي نامعتبر"); break;
		case 65: strcpy (message, "محدودیت در تعداد برداشت"); break;
		case 66: strcpy (message, "شماره حساب غیرفعال"); break;
		case 67: strcpy (message, "کارت ضبط شد"); break;
		case 68: strcpy (message, "جواب دریافتی با تاخیر آمده"); break;
		case 75: strcpy (message, "تعداد رمز غلط بیش از حدمجاز"); break;
		case 76: strcpy (message, "مبلغ نامعتبر"); break;
		case 77: strcpy (message, "روز کاری نامعتبر"); break;
		case 78: strcpy (message, "کارت غيرفعال"); break;
		case 79: strcpy (message, "حساب تعریف نشده"); break;
		case 80: strcpy (message, "اشکال در پردازش تراکنش"); break;
		case 83: strcpy (message, "سرويس دهنده يا شاپرک غيرفعال"); break;
		case 84: strcpy (message, "سوییچ صادرکننده غیرفعال"); break;
		case 86: strcpy (message, "بانک صادرکننده غيرفعال"); break;
		case 87: strcpy (message, "خطاي دروني مرکز"); break;
		case 88: strcpy (message, "خطاي دروني مرکز"); break;
		case 89: strcpy (message, "داده ها نامعتبر"); break;
		case 90: strcpy (message, "درحال پردازش پایان روز"); break;
		case 91: strcpy (message, "عدم دریافت پاسخ"); break;
		case 92: strcpy (message, "صادر کننده کارت نامعتبر"); break;
		case 93: strcpy (message, "تراکنش کامل نشده"); break;
		case 94: strcpy (message, "تراکنش تکراری"); break;
		case 95: strcpy (message, "رمز قبلی غلط"); break;
		case 96: strcpy (message, "اشکال درعملکرد سيستم"); break;

		default:	break;
	}
}

char * getUiMessageR(int index)
{
	char msg[128] = { 0 };
	getUiMessage(index, msg);
	return msg;
}

static char *getBankName (int index, char* bankname)
{
	switch (index)
	{
		case 0: strcpy (bankname, "توسعه"); break;
		case 1: strcpy (bankname, "ملت"); break;
		case 2: strcpy (bankname, "سپه"); break;
		case 3: strcpy (bankname, "ايران زمين"); break;
		case 4: strcpy (bankname, "سپه"); break;
		case 5: strcpy (bankname, "رسالت"); break;
		case 6: strcpy (bankname, "سپه"); break;
		case 7: strcpy (bankname, "گردشگري"); break;
		case 8: strcpy (bankname, "مرکزي"); break;
		case 9: strcpy (bankname, "سپه"); break;
		case 10: strcpy (bankname, "مهر ايران"); break;
		case 11: strcpy (bankname, "ملي"); break;
		case 12: strcpy (bankname, "سپه"); break;
		case 13: strcpy (bankname, "توسعه صادرات"); break;
		case 14: strcpy (bankname, "صنعت و معدن"); break;
		case 15: strcpy (bankname, "کشاورزي"); break;
		case 16: strcpy (bankname, "مسکن"); break;
		case 17: strcpy (bankname, "پست بانک"); break;
		case 18: strcpy (bankname, "توسعه تعاون"); break;
		case 19: strcpy (bankname, "اقتصاد نوين"); break;
		case 20: strcpy (bankname, "پارسيان"); break;
		case 21: strcpy (bankname, "پاسارگاد"); break;
		case 22: strcpy (bankname, "کارآفرين"); break;
		case 23: strcpy (bankname, "سامان"); break;
		case 24: strcpy (bankname, "سينا"); break;
		case 25: strcpy (bankname, "سرمايه"); break;
		case 26: strcpy (bankname, "آينده"); break;
		case 27: strcpy (bankname, "شهر"); break;
		case 28: strcpy (bankname, "دي"); break;
		case 29: strcpy (bankname, "صادرات"); break;
		case 30: strcpy (bankname, "ملل"); break;
		case 31: strcpy (bankname, "تجارت"); break;
		case 32: strcpy (bankname, "رفاه"); break;
		case 33: strcpy (bankname, "مرکزی"); break;
		case 34: strcpy (bankname, "خاورمیانه"); break;
		case 35: strcpy (bankname, "ایران و ونزویلا"); break;
		case 36: strcpy (bankname, "موسسه نور"); break;
		case 37: strcpy (bankname, "سپه"); break;

		default:	break;
	}
	return bankname;
}
static char *getBankTitle(char *bin, char *bankName)
{
	long iBin = my_atol(bin);

	switch (iBin)
	{
	case 628157:
		strcpy(bankName, BANK_TOSEH);
		break;

	case 610433:
	case 991975:
		strcpy(bankName, BANK_MELLAT);
		break;

	case 505785:
		strcpy(bankName, BANK_IRAN_ZAMIN);
		break;

	case 504172:
		strcpy(bankName, BANK_RESALAT);
		break;

	case 505416:
		strcpy(bankName, BANK_GARDESHGARI);
		break;

	case 636795:
		strcpy(bankName, BANK_MARKAZI);
		break;

	case 606373:
		strcpy(bankName, BANK_MEHR_IRAN);
		break;

	case 603799:
		strcpy(bankName, BANK_MELLI);
		break;

	case 627648:
	case 207177:
	case 827648:
		strcpy(bankName, BANK_TOSEH_SADERAT);
		break;

	case 627961:
	case 639217:
		strcpy(bankName, BANK_SANAT_MADAN);
		break;

	case 603770:
		strcpy(bankName, BANK_KESHAVARZI);
		break;

	case 628023:
		strcpy(bankName, BANK_MASKAN);
		break;

	case 627760:
		strcpy(bankName, BANK_POST);
		break;

	case 502908:
		strcpy(bankName, BANK_TOSEH_TAAVON);
		break;

	case 627412:
		strcpy(bankName, BANK_EGHTESAD_NOVIN);
		break;

	case 622108:
	case 622106:
	case 627884:
	case 639194:
		strcpy(bankName, BANK_PARSIAN);
		break;

	case 502229:
	case 639347:
		strcpy(bankName, BANK_PASARGAD);
		break;

	case 627488:
	case 502910:
		strcpy(bankName, BANK_KARAFARIN);
		break;

	case 621986:
		strcpy(bankName, BANK_SAMAN);
		break;

	case 639346:
		strcpy(bankName, BANK_SINA);
		break;

	case 639607:
		strcpy(bankName, BANK_SARMAYEH);
		break;

	case 636214:
	case 186214:
		strcpy(bankName, BANK_AYANDEH);
		break;

	case 502806:
	case 504706:
		strcpy(bankName, BANK_SHAHR);
		break;

	case 502937:
	case 502938:
		strcpy(bankName, BANK_DEY);
		break;

	case 603769:
		strcpy(bankName, BANK_SADERAT);
		break;

	case 606256:
		strcpy(bankName, BANK_MELLAL);
		break;

	case 627353:
	case 585983:
		strcpy(bankName, BANK_TEJARAT);
		break;

	case 589463:
		strcpy(bankName, BANK_REFAH);
		break;

	case 507677:
		strcpy(bankName, BANK_ETEBARI_NOOR);
		break;

	case 585947:
	case 505809:
		strcpy(bankName, BANK_KHAVAR_MIYANEH);
		break;

	case 581874:
		strcpy(bankName, BANK_VENEZOELA);
		break;


	case 604932:
	case 589210:
	case 635949:
	case 639370:
	case 639599:
	case 505801:
	case 627381:
	case 636949:
		strcpy(bankName, BANK_SEPAH);
		break;




	default:
		break;
	}

	return bankName;
}

int  getIbanBankName(char *iban, char *bankName)
{
	int result = 0;

	// ToDo : pubStrStartsWith
	// if (pubStrStartsWith(iban, (char*) "055", 3) == TRUE) {
	// 	getBankName(19, bankName); // EghtesadNovin
	// } else if (pubStrStartsWith(iban, (char*) "054", 3) == TRUE) {
	// 	getBankName(20, bankName); // Parsian
	// } else if (pubStrStartsWith(iban, (char*) "057", 3) == TRUE) {
	// 	getBankName(21, bankName); // Pasargad
	// } else if (pubStrStartsWith(iban, (char*) "021", 3) == TRUE) {
	// 	getBankName(17, bankName); // PostBank
	// } else if (pubStrStartsWith(iban, (char*) "018", 3) == TRUE) {
	// 	getBankName(31, bankName); // Tejarat
	// } else if (pubStrStartsWith(iban, (char*) "051", 3) == TRUE) {
	// 	getBankName(0, bankName); // Tose'e
	// } else if (pubStrStartsWith(iban, (char*) "020", 3) == TRUE) {
	// 	getBankName(13, bankName); // Tose'e Saderat
	// } else if (pubStrStartsWith(iban, (char*) "013", 3) == TRUE) {
	// 	getBankName(32, bankName); // Refah
	// } else if (pubStrStartsWith(iban, (char*) "056", 3) == TRUE) {
	// 	getBankName(23, bankName); // Saman
	// } else if (pubStrStartsWith(iban, (char*) "015", 3) == TRUE) {
	// 	getBankName(12, bankName); // Sepah
	// } else if (pubStrStartsWith(iban, (char*) "019", 3) == TRUE) {
	// 	getBankName(29, bankName); // Saderat
	// } else if (pubStrStartsWith(iban, (char*) "011", 3) == TRUE) {
	// 	getBankName(14, bankName); // Sanat Madan
	// } else if (pubStrStartsWith(iban, (char*) "053", 3) == TRUE) {
	// 	getBankName(22, bankName); // Karafarin
	// } else if (pubStrStartsWith(iban, (char*) "016", 3) == TRUE) {
	// 	getBankName(15, bankName); // Keshavarzi
	// } else if (pubStrStartsWith(iban, (char*) "010", 3) == TRUE) {
	// 	getBankName(8, bankName); // Central
	// } else if (pubStrStartsWith(iban, (char*) "014", 3) == TRUE) {
	// 	getBankName(16, bankName); // Maskan
	// } else if (pubStrStartsWith(iban, (char*) "012", 3) == TRUE) {
	// 	getBankName(1, bankName); // Mellat
	// } else if (pubStrStartsWith(iban, (char*) "017", 3) == TRUE) {
	// 	getBankName(11, bankName); // Melli
	// } else if (pubStrStartsWith(iban, (char*) "061", 3) == TRUE) {
	// 	getBankName(27, bankName); // Shahr
	// } else if (pubStrStartsWith(iban, (char*) "022", 3) == TRUE) {
	// 	getBankName(18, bankName); // Tose'e Ta'avon
	// } else if (pubStrStartsWith(iban, (char*) "066", 3) == TRUE) {
	// 	getBankName(28, bankName); // Dey
	// } else if (pubStrStartsWith(iban, (char*) "070", 3) == TRUE) {
	// 	getBankName(5, bankName); // Resalat
	// } else if (pubStrStartsWith(iban, (char*) "058", 3) == TRUE) {
	// 	getBankName(25, bankName); // Sarmayeh
	// } else if (pubStrStartsWith(iban, (char*) "064", 3) == TRUE) {
	// 	getBankName(7, bankName); // Ghardeshgari
	// } else if (pubStrStartsWith(iban, (char*) "069", 3) == TRUE) {
	// 	getBankName(3, bankName); // Iran Zamin
	// } else if (pubStrStartsWith(iban, (char*) "073", 3) == TRUE) {
	// 	getBankName(2, bankName); // Sepah(last kosar)
	// } else if (pubStrStartsWith(iban, (char*) "078", 3) == TRUE) {
	// 	getBankName(34, bankName); // Khavar Mianeh
	// } else if (pubStrStartsWith(iban, (char*) "060", 3) == TRUE) {
	// 	getBankName(9, bankName); // Sepah(last Mehr)
	// } else if (pubStrStartsWith(iban, (char*) "063", 3) == TRUE) {
	// 	getBankName(37, bankName); // Sepah(last Ansar)
	// } else if (pubStrStartsWith(iban, (char*) "062", 3) == TRUE) {
	// 	getBankName(26, bankName); // Ayandeh
	// } else if (pubStrStartsWith(iban, (char*) "065", 3) == TRUE) {
	// 	getBankName(4, bankName); // Sepah(last Hekmat)
	// } else if (pubStrStartsWith(iban, (char*) "059", 3) == TRUE) {
	// 	getBankName(24, bankName); // Sina
	// } else if (pubStrStartsWith(iban, (char*) "052", 3) == TRUE) {
	// 	getBankName(6, bankName); // Sepah(last Ghavamin)
	// } else if (pubStrStartsWith(iban, (char*) "095", 3) == TRUE) {
	// 	getBankName(35, bankName); // Iran Venezoela
	// } else if (pubStrStartsWith(iban, (char*) "080", 3) == TRUE) {
	// 	getBankName(36, bankName); // Noor Institute
	// } else {
	// 	getBankName(347, bankName); // Other
	// 	result = 1;
	// }
	return result;
}
int  getBankCardInfo(char *pan, char *bankName, char *maskedPan)
{
	int result = 0;
	char bin[6+1] = { 0 };
	char last[4+1] = { 0 };

	memset (bin, 0x00, sizeof(bin));
	memcpy (bin,  pan+0,  6);
	getBankTitle(bin, bankName);
	memset (last, 0x00, sizeof(last));
	memcpy (last,  pan+12,  4);
	strcpy (maskedPan, bin);
	strcat (maskedPan, "-X-");
	strcat (maskedPan, last);

	return result;
}

void convertStrNoNumber(char *source, int len, unsigned char hex, int startCompare, int endCompare, char *dest)
{
	char winChar[52][5] = { " ",				// Space
			" ",				// Space
			"0",				// 0
			"1",				// 1
			"2",				// 2
			"3",				// 3
			"4",				// 4
			"5",				// 5
			"6",				// 6
			"7",				// 7
			"8",				// 8
			"9",				// 9
			"،",				// Comma
			"~",				// Stretch
			"؟",				// Question
			"آ",				// Alef (Madda)
			"ئ",				// Yeh (Hamza)
			"ء",				// Hamza
			"ا",				// Alef
			"ب",				// Beh
			"پ",				// Peh
			"ت",				// Teh
			"ث",				// Theh
			"ج",				// Jeem
			"چ",				// Tcheh
			"ح",				// Hah
			"خ",				// Khah
			"د",				// Dal
			"ذ",				// Thal
			"ر",				// Reh
			"ز",				// Zein
			"ژ",				// Jeh
			"س",				// Seen
			"ش",				// Sheen
			"ص",				// Sad
			"ض",				// Dad
			"ط",				// Tah
			"ظ",				// Zah
			"ع",				// Ain
			"غ",				// Ghain
			"ف",				// Feh
			"ق",				// Qaf
			"ک",				// Kaf
			"ک",				// Kaf
			"گ",				// Gaf
			"ل",				// Lam
			"م",				// Meem
			"ن",				// Noon
			"و",				// Waw
			"ه",				// Heh
			"ی",				// Yeh
			"ی"					// Yeh
			};
	int codePage[52][7] = {
	// coherency (0x00 : none, 0x01 : before, 0x02 : after, 0x03 : both
	// 4 iran system		         ,arabic,unicode,coherency
			{ 0x20, 0x20, 0x20, 0x20, 0x20, 0x0020, 0x00 },				// Space
			{ 0xFF, 0xFF, 0xFF, 0xFF, 0x2D, 0x0020, 0x00 },				// Space
			{ 0x80, 0x80, 0x80, 0x80, 0x30, 0x0030, 0x00 },				// 0
			{ 0x81, 0x81, 0x81, 0x81, 0x31, 0x0031, 0x00 },				// 1
			{ 0x82, 0x82, 0x82, 0x82, 0x32, 0x0032, 0x00 },				// 2
			{ 0x83, 0x83, 0x83, 0x83, 0x33, 0x0033, 0x00 },				// 3
			{ 0x84, 0x84, 0x84, 0x84, 0x34, 0x0034, 0x00 },				// 4
			{ 0x85, 0x85, 0x85, 0x85, 0x35, 0x0035, 0x00 },				// 5
			{ 0x86, 0x86, 0x86, 0x86, 0x36, 0x0036, 0x00 },				// 6
			{ 0x87, 0x87, 0x87, 0x87, 0x37, 0x0037, 0x00 },				// 7
			{ 0x88, 0x88, 0x88, 0x88, 0x38, 0x0038, 0x00 },				// 8
			{ 0x89, 0x89, 0x89, 0x89, 0x39, 0x0039, 0x00 },				// 9
			{ 0x8A, 0x8A, 0x8A, 0x8A, 0xA1, 0x060C, 0x00 },				// Comma
			{ 0x8B, 0x8B, 0x8B, 0x8B, 0xDC, 0x0640, 0x02 },			// Stretch
			{ 0x8C, 0x8C, 0x8C, 0x8C, 0x3F, 0x061F, 0x00 },			// Question
			{ 0x8D, 0x8D, 0x8D, 0x8D, 0xC2, 0x0622, 0x01 },		// Alef (Madda)
			{ 0x8E, 0x8E, 0x8E, 0x8E, 0xC6, 0x0626, 0x02 },		// Yeh (Hamza)
			{ 0x8F, 0x8F, 0x8F, 0x8F, 0xC1, 0x0621, 0x00 },				// Hamza
			{ 0x90, 0x90, 0x91, 0x91, 0xC7, 0x0627, 0x01 },				// Alef
			{ 0x92, 0x93, 0x92, 0x93, 0xC8, 0x0628, 0x02 },				// Beh
			{ 0x94, 0x95, 0x94, 0x95, 0x81, 0x067E, 0x02 },				// Peh
			{ 0x96, 0x97, 0x96, 0x97, 0xCA, 0x062A, 0x02 },				// Teh
			{ 0x98, 0x99, 0x98, 0x99, 0xCB, 0x062B, 0x02 },				// Theh
			{ 0x9A, 0x9B, 0x9A, 0x9B, 0xCC, 0x062C, 0x02 },				// Jeem
			{ 0x9C, 0x9D, 0x9C, 0x9D, 0x8D, 0x0686, 0x02 },				// Tcheh
			{ 0x9E, 0x9F, 0x9E, 0x9F, 0xCD, 0x062D, 0x02 },				// Hah
			{ 0xA0, 0xA1, 0xA0, 0xA1, 0xCE, 0x062E, 0x02 },				// Khah
			{ 0xA2, 0xA2, 0xA2, 0xA2, 0xCF, 0x062F, 0x01 },				// Dal
			{ 0xA3, 0xA3, 0xA3, 0xA3, 0xD0, 0x0630, 0x01 },				// Thal
			{ 0xA4, 0xA4, 0xA4, 0xA4, 0xD1, 0x0631, 0x01 },				// Reh
			{ 0xA5, 0xA5, 0xA5, 0xA5, 0xD2, 0x0632, 0x01 },				// Zein
			{ 0xA6, 0xA6, 0xA6, 0xA6, 0x8E, 0x0698, 0x01 },				// Jeh
			{ 0xA7, 0xA8, 0xA7, 0xA8, 0xD3, 0x0633, 0x02 },				// Seen
			{ 0xA9, 0xAA, 0xA9, 0xAA, 0xD4, 0x0634, 0x02 },				// Sheen
			{ 0xAB, 0xAC, 0xAB, 0xAC, 0xD5, 0x0635, 0x02 },				// Sad
			{ 0xAD, 0xAE, 0xAD, 0xAE, 0xD6, 0x0636, 0x02 },				// Dad
			{ 0xAF, 0xAF, 0xAF, 0xAF, 0xD8, 0x0637, 0x03 },				// Tah
			{ 0xE0, 0xE0, 0xE0, 0xE0, 0xD9, 0x0638, 0x03 },				// Zah
			{ 0xE1, 0xE4, 0xE2, 0xE3, 0xDA, 0x0639, 0x03 },				// Ain
			{ 0xE5, 0xE8, 0xE6, 0xE7, 0xDB, 0x063A, 0x03 },				// Ghain
			{ 0xE9, 0xEA, 0xE9, 0xEA, 0xDD, 0x0641, 0x02 },				// Feh
			{ 0xEB, 0xEC, 0xEB, 0xEC, 0xDE, 0x0642, 0x02 },				// Qaf
			{ 0xED, 0xEE, 0xED, 0xEE, 0xDF, 0x06A9, 0x02 },			// Kaf <===
			{ 0xED, 0xEE, 0xED, 0xEE, 0x98, 0x06A9, 0x02 },			// Kaf <===
			{ 0xEF, 0xF0, 0xEF, 0xF0, 0x90, 0x06AF, 0x02 },				// Gaf
			{ 0xF1, 0xF3, 0xF1, 0xF3, 0xE1, 0x0644, 0x02 },				// Lam
			{ 0xF4, 0xF5, 0xF4, 0xF5, 0xE3, 0x0645, 0x02 },				// Meem
			{ 0xF6, 0xF7, 0xF6, 0xF7, 0xE4, 0x0646, 0x02 },				// Noon
			{ 0xF8, 0xF8, 0xF8, 0xF8, 0xE6, 0x0648, 0x01 },				// Waw
			{ 0xF9, 0xFB, 0xF9, 0xFA, 0xE5, 0x0647, 0x03 },				// Heh
			{ 0xFD, 0xFE, 0xFC, 0xFE, 0xEC, 0x06CC, 0x03 },			// Yeh <===
			{ 0xFD, 0xFE, 0xFC, 0xFE, 0xED, 0x06CC, 0x03 }			// Yeh <===
	};
	unsigned char input[256];
	//int iMax = strlen(source);
	int i;

	memset(input, 0x00, sizeof(input));
	if (hex == 0)
		memcpy(input, source, len);
	// else
		// ToDo : pubHexStringToBytes(source, len, input);

	for (i = 0; i < len; i++) {
		int c = input[i];
		int bFound = 0;
		int j = 0;
		int jMax = 52;
		for (j = 0; j < jMax; j++) {
			int k;
			for (k = startCompare; k < endCompare; k++) {
				if (c == codePage[j][k]) {
					strcat(dest, winChar[j]);
					bFound = 1;
					break;
				}
			} // for (int k = 4; k < 5; k++)

			if (bFound)
				break;
		}
	} // for (int i = 0; i < iMax; i++)
}
void convertStr(char *source, int len, unsigned char hex, int startCompare, int endCompare, char *dest)
{
	char winChar[52][5] = { " ",				// Space
			" ",				// Space
			"۰",				// 0
			"۱",				// 1
			"۲",				// 2
			"۳",				// 3
			"۴",				// 4
			"۵",				// 5
			"۶",				// 6
			"۷",				// 7
			"۸",				// 8
			"۹",				// 9
			"،",				// Comma
			"~",				// Stretch
			"؟",				// Question
			"آ",				// Alef (Madda)
			"ئ",				// Yeh (Hamza)
			"ء",				// Hamza
			"ا",				// Alef
			"ب",				// Beh
			"پ",				// Peh
			"ت",				// Teh
			"ث",				// Theh
			"ج",				// Jeem
			"چ",				// Tcheh
			"ح",				// Hah
			"خ",				// Khah
			"د",				// Dal
			"ذ",				// Thal
			"ر",				// Reh
			"ز",				// Zein
			"ژ",				// Jeh
			"س",				// Seen
			"ش",				// Sheen
			"ص",				// Sad
			"ض",				// Dad
			"ط",				// Tah
			"ظ",				// Zah
			"ع",				// Ain
			"غ",				// Ghain
			"ف",				// Feh
			"ق",				// Qaf
			"ک",				// Kaf
			"ک",				// Kaf
			"گ",				// Gaf
			"ل",				// Lam
			"م",				// Meem
			"ن",				// Noon
			"و",				// Waw
			"ه",				// Heh
			"ی",				// Yeh
			"ی"					// Yeh
			};
	int codePage[52][7] = {
	// coherency (0x00 : none, 0x01 : before, 0x02 : after, 0x03 : both
	// 4 iran system		         ,arabic,unicode,coherency
			{ 0x20, 0x20, 0x20, 0x20, 0x20, 0x0020, 0x00 },				// Space
			{ 0xFF, 0xFF, 0xFF, 0xFF, 0x2D, 0x0020, 0x00 },				// Space
			{ 0x80, 0x80, 0x80, 0x80, 0x30, 0x0030, 0x00 },				// 0
			{ 0x81, 0x81, 0x81, 0x81, 0x31, 0x0031, 0x00 },				// 1
			{ 0x82, 0x82, 0x82, 0x82, 0x32, 0x0032, 0x00 },				// 2
			{ 0x83, 0x83, 0x83, 0x83, 0x33, 0x0033, 0x00 },				// 3
			{ 0x84, 0x84, 0x84, 0x84, 0x34, 0x0034, 0x00 },				// 4
			{ 0x85, 0x85, 0x85, 0x85, 0x35, 0x0035, 0x00 },				// 5
			{ 0x86, 0x86, 0x86, 0x86, 0x36, 0x0036, 0x00 },				// 6
			{ 0x87, 0x87, 0x87, 0x87, 0x37, 0x0037, 0x00 },				// 7
			{ 0x88, 0x88, 0x88, 0x88, 0x38, 0x0038, 0x00 },				// 8
			{ 0x89, 0x89, 0x89, 0x89, 0x39, 0x0039, 0x00 },				// 9
			{ 0x8A, 0x8A, 0x8A, 0x8A, 0xA1, 0x060C, 0x00 },				// Comma
			{ 0x8B, 0x8B, 0x8B, 0x8B, 0xDC, 0x0640, 0x02 },			// Stretch
			{ 0x8C, 0x8C, 0x8C, 0x8C, 0x3F, 0x061F, 0x00 },			// Question
			{ 0x8D, 0x8D, 0x8D, 0x8D, 0xC2, 0x0622, 0x01 },		// Alef (Madda)
			{ 0x8E, 0x8E, 0x8E, 0x8E, 0xC6, 0x0626, 0x02 },		// Yeh (Hamza)
			{ 0x8F, 0x8F, 0x8F, 0x8F, 0xC1, 0x0621, 0x00 },				// Hamza
			{ 0x90, 0x90, 0x91, 0x91, 0xC7, 0x0627, 0x01 },				// Alef
			{ 0x92, 0x93, 0x92, 0x93, 0xC8, 0x0628, 0x02 },				// Beh
			{ 0x94, 0x95, 0x94, 0x95, 0x81, 0x067E, 0x02 },				// Peh
			{ 0x96, 0x97, 0x96, 0x97, 0xCA, 0x062A, 0x02 },				// Teh
			{ 0x98, 0x99, 0x98, 0x99, 0xCB, 0x062B, 0x02 },				// Theh
			{ 0x9A, 0x9B, 0x9A, 0x9B, 0xCC, 0x062C, 0x02 },				// Jeem
			{ 0x9C, 0x9D, 0x9C, 0x9D, 0x8D, 0x0686, 0x02 },				// Tcheh
			{ 0x9E, 0x9F, 0x9E, 0x9F, 0xCD, 0x062D, 0x02 },				// Hah
			{ 0xA0, 0xA1, 0xA0, 0xA1, 0xCE, 0x062E, 0x02 },				// Khah
			{ 0xA2, 0xA2, 0xA2, 0xA2, 0xCF, 0x062F, 0x01 },				// Dal
			{ 0xA3, 0xA3, 0xA3, 0xA3, 0xD0, 0x0630, 0x01 },				// Thal
			{ 0xA4, 0xA4, 0xA4, 0xA4, 0xD1, 0x0631, 0x01 },				// Reh
			{ 0xA5, 0xA5, 0xA5, 0xA5, 0xD2, 0x0632, 0x01 },				// Zein
			{ 0xA6, 0xA6, 0xA6, 0xA6, 0x8E, 0x0698, 0x01 },				// Jeh
			{ 0xA7, 0xA8, 0xA7, 0xA8, 0xD3, 0x0633, 0x02 },				// Seen
			{ 0xA9, 0xAA, 0xA9, 0xAA, 0xD4, 0x0634, 0x02 },				// Sheen
			{ 0xAB, 0xAC, 0xAB, 0xAC, 0xD5, 0x0635, 0x02 },				// Sad
			{ 0xAD, 0xAE, 0xAD, 0xAE, 0xD6, 0x0636, 0x02 },				// Dad
			{ 0xAF, 0xAF, 0xAF, 0xAF, 0xD8, 0x0637, 0x03 },				// Tah
			{ 0xE0, 0xE0, 0xE0, 0xE0, 0xD9, 0x0638, 0x03 },				// Zah
			{ 0xE1, 0xE4, 0xE2, 0xE3, 0xDA, 0x0639, 0x03 },				// Ain
			{ 0xE5, 0xE8, 0xE6, 0xE7, 0xDB, 0x063A, 0x03 },				// Ghain
			{ 0xE9, 0xEA, 0xE9, 0xEA, 0xDD, 0x0641, 0x02 },				// Feh
			{ 0xEB, 0xEC, 0xEB, 0xEC, 0xDE, 0x0642, 0x02 },				// Qaf
			{ 0xED, 0xEE, 0xED, 0xEE, 0xDF, 0x06A9, 0x02 },			// Kaf <===
			{ 0xED, 0xEE, 0xED, 0xEE, 0x98, 0x06A9, 0x02 },			// Kaf <===
			{ 0xEF, 0xF0, 0xEF, 0xF0, 0x90, 0x06AF, 0x02 },				// Gaf
			{ 0xF1, 0xF3, 0xF1, 0xF3, 0xE1, 0x0644, 0x02 },				// Lam
			{ 0xF4, 0xF5, 0xF4, 0xF5, 0xE3, 0x0645, 0x02 },				// Meem
			{ 0xF6, 0xF7, 0xF6, 0xF7, 0xE4, 0x0646, 0x02 },				// Noon
			{ 0xF8, 0xF8, 0xF8, 0xF8, 0xE6, 0x0648, 0x01 },				// Waw
			{ 0xF9, 0xFB, 0xF9, 0xFA, 0xE5, 0x0647, 0x03 },				// Heh
			{ 0xFD, 0xFE, 0xFC, 0xFE, 0xEC, 0x06CC, 0x03 },			// Yeh <===
			{ 0xFD, 0xFE, 0xFC, 0xFE, 0xED, 0x06CC, 0x03 }			// Yeh <===
	};
	unsigned char input[256];
	//int iMax = strlen(source);
	int i;

	memset(input, 0x00, sizeof(input));
	if (hex == 0)
		memcpy(input, source, len);
	// else
		// ToDo : pubHexStringToBytes(source, len, input);

	for (i = 0; i < len; i++) {
		int c = input[i];
		int bFound = 0;
		int j = 0;
		int jMax = 52;
		for (j = 0; j < jMax; j++) {
			int k;
			for (k = startCompare; k < endCompare; k++) {
				if (c == codePage[j][k]) {
					strcat(dest, winChar[j]);
					bFound = 1;
					break;
				}
			} // for (int k = 4; k < 5; k++)

			if (bFound)
				break;
		}
	} // for (int i = 0; i < iMax; i++)
}
void convertStrX(char *source, int len, unsigned char hex, int startCompare, int endCompare, char *dest)
{
	char winChar[52][5] =
	{
			" ",				// 0-Space
			" ",				// 1-Space
			"۰",				// 2-0
			"۱",				// 3-1
			"۲",				// 4-2
			"۳",				// 5-3
			"۴",				// 6-4
			"۵",				// 7-5
			"۶",				// 8-6
			"۷",				// 9-7
			"۸",				// 10-8
			"۹",				// 11-9
			"،",					// 12-Comma
			"~",				// 13-Stretch
			"؟",				// Question - 14
			"آ",					// Alef (Madda) - 15
			"ئ",				// Yeh (Hamza) - 16
			"ء",					// Hamza - 17
			"ا",					// Alef - 18
			"ب",				// Beh
			"پ",				// Peh
			"ت",				// Teh
			"ث",				// Theh
			"ج",				// Jeem
			"چ",				// Tcheh
			"ح",				// Hah
			"خ",				// Khah
			"د",					// Dal
			"ذ",					// Thal
			"ر",					// Reh
			"ز",					// Zein
			"ژ",					// Jeh
			"س",				// Seen
			"ش",				// Sheen
			"ص",				// Sad
			"ض",				// Dad
			"ط",				// Tah
			"ظ",				// Zah
			"ع",				// Ain
			"غ",				// Ghain
			"ف",				// Feh
			"ق",				// Qaf
			"ک",				// Kaf
			"ک",				// Kaf
			"گ",				// Gaf
			"ل",				// Lam
			"م",					// Meem
			"ن",				// Noon
			"و",					// Waw
			"ه",					// Heh
			"ی",				// Yeh
			"ی"					// Yeh
			};
	int codePage[52][7] =
	{
	// coherency (0x00 : none, 0x01 : before, 0x02 : after, 0x03 : both
	// 4 iran system		         ,arabic,unicode,coherency
			{ 0x20, 0x20, 0x20, 0x20, 0x20, 0x0020, 0x00 },				// 0-Space
			{ 0xFF, 0xFF, 0xFF, 0xFF, 0x2D, 0x0020, 0x00 },				// 1-Space
			{ 0x80, 0x80, 0x80, 0x80, 0x30, 0x0030, 0x00 },				// 2-0
			{ 0x81, 0x81, 0x81, 0x81, 0x31, 0x0031, 0x00 },				// 3-1
			{ 0x82, 0x82, 0x82, 0x82, 0x32, 0x0032, 0x00 },				// 4-2
			{ 0x83, 0x83, 0x83, 0x83, 0x33, 0x0033, 0x00 },				// 5-3
			{ 0x84, 0x84, 0x84, 0x84, 0x34, 0x0034, 0x00 },				// 6-4
			{ 0x85, 0x85, 0x85, 0x85, 0x35, 0x0035, 0x00 },				// 7-5
			{ 0x86, 0x86, 0x86, 0x86, 0x36, 0x0036, 0x00 },				// 8-6
			{ 0x87, 0x87, 0x87, 0x87, 0x37, 0x0037, 0x00 },				// 9-7
			{ 0x88, 0x88, 0x88, 0x88, 0x38, 0x0038, 0x00 },				// 10-8
			{ 0x89, 0x89, 0x89, 0x89, 0x39, 0x0039, 0x00 },				// 11-9
			{ 0x8A, 0x8A, 0x8A, 0x8A, 0xA1, 0x060C, 0x00 },				// 12-Comma
			{ 0x8B, 0x8B, 0x8B, 0x8B, 0xDC, 0x0640, 0x02 },				// 13-Stretch
			{ 0x8C, 0x8C, 0x8C, 0x8C, 0x3F, 0x061F, 0x00 },				// 14-Question
			{ 0x8D, 0x8D, 0x8D, 0x8D, 0xC2, 0x0622, 0x01 },				// 15-Alef (Madda)
			{ 0x8E, 0x8E, 0x8E, 0x8E, 0xC6, 0x0626, 0x02 },				// 16-Yeh (Hamza)
			{ 0x8F, 0x8F, 0x8F, 0x8F, 0xC1, 0x0621, 0x00 },				// 17-Hamza
			{ 0x90, 0x90, 0x91, 0x91, 0xC7, 0x0627, 0x01 },				// 18-Alef
			{ 0x92, 0x93, 0x92, 0x93, 0xC8, 0x0628, 0x02 },				// Beh
			{ 0x94, 0x95, 0x94, 0x95, 0x81, 0x067E, 0x02 },				// Peh
			{ 0x96, 0x97, 0x96, 0x97, 0xCA, 0x062A, 0x02 },				// Teh
			{ 0x98, 0x99, 0x98, 0x99, 0xCB, 0x062B, 0x02 },				// Theh
			{ 0x9A, 0x9B, 0x9A, 0x9B, 0xCC, 0x062C, 0x02 },				// Jeem
			{ 0x9C, 0x9D, 0x9C, 0x9D, 0x8D, 0x0686, 0x02 },				// Tcheh
			{ 0x9E, 0x9F, 0x9E, 0x9F, 0xCD, 0x062D, 0x02 },				// Hah
			{ 0xA0, 0xA1, 0xA0, 0xA1, 0xCE, 0x062E, 0x02 },				// Khah
			{ 0xA2, 0xA2, 0xA2, 0xA2, 0xCF, 0x062F, 0x01 },				// Dal
			{ 0xA3, 0xA3, 0xA3, 0xA3, 0xD0, 0x0630, 0x01 },				// Thal
			{ 0xA4, 0xA4, 0xA4, 0xA4, 0xD1, 0x0631, 0x01 },				// Reh
			{ 0xA5, 0xA5, 0xA5, 0xA5, 0xD2, 0x0632, 0x01 },				// Zein
			{ 0xA6, 0xA6, 0xA6, 0xA6, 0x8E, 0x0698, 0x01 },				// Jeh
			{ 0xA7, 0xA8, 0xA7, 0xA8, 0xD3, 0x0633, 0x02 },				// Seen
			{ 0xA9, 0xAA, 0xA9, 0xAA, 0xD4, 0x0634, 0x02 },				// Sheen
			{ 0xAB, 0xAC, 0xAB, 0xAC, 0xD5, 0x0635, 0x02 },				// Sad
			{ 0xAD, 0xAE, 0xAD, 0xAE, 0xD6, 0x0636, 0x02 },				// Dad
			{ 0xAF, 0xAF, 0xAF, 0xAF, 0xD8, 0x0637, 0x03 },				// Tah
			{ 0xE0, 0xE0, 0xE0, 0xE0, 0xD9, 0x0638, 0x03 },				// Zah
			{ 0xE1, 0xE4, 0xE2, 0xE3, 0xDA, 0x0639, 0x03 },				// Ain
			{ 0xE5, 0xE8, 0xE6, 0xE7, 0xDB, 0x063A, 0x03 },				// Ghain
			{ 0xE9, 0xEA, 0xE9, 0xEA, 0xDD, 0x0641, 0x02 },				// Feh
			{ 0xEB, 0xEC, 0xEB, 0xEC, 0xDE, 0x0642, 0x02 },				// Qaf
			{ 0xED, 0xEE, 0xED, 0xEE, 0xDF, 0x06A9, 0x02 },			// Kaf <===
			{ 0xED, 0xEE, 0xED, 0xEE, 0x98, 0x06A9, 0x02 },			// Kaf <===
			{ 0xEF, 0xF0, 0xEF, 0xF0, 0x90, 0x06AF, 0x02 },				// Gaf
			{ 0xF1, 0xF3, 0xF1, 0xF3, 0xE1, 0x0644, 0x02 },				// Lam
			{ 0xF4, 0xF5, 0xF4, 0xF5, 0xE3, 0x0645, 0x02 },				// Meem
			{ 0xF6, 0xF7, 0xF6, 0xF7, 0xE4, 0x0646, 0x02 },				// Noon
			{ 0xF8, 0xF8, 0xF8, 0xF8, 0xE6, 0x0648, 0x01 },				// Waw
			{ 0xF9, 0xFB, 0xF9, 0xFA, 0xE5, 0x0647, 0x03 },				// Heh
			{ 0xFD, 0xFE, 0xFC, 0xFE, 0xEC, 0x06CC, 0x03 },			// Yeh <===
			{ 0xFD, 0xFE, 0xFC, 0xFE, 0xED, 0x06CC, 0x03 }			// Yeh <===
	};
	unsigned char input[256];
	//int iMax = strlen(source);
	int i;

	memset (input, 0x00, sizeof(input));
	if (hex == 0)
		memcpy(input, source, len);
	// else
		// ToDo : pubHexStringToBytes(source, len/2, input);

	for (i = 0; i < len; i++)
	{
		int c = input[i];
		int bFound = 0;
		int j = 0;
		int jMax = 52;
		for (j = 0; j < jMax; j++)
		{
			int k;
			for (k = startCompare; k < endCompare; k++)
			{
				if (c == codePage[j][k])
				{
					strcat(dest, winChar[j]);
					bFound = 1;
					break;
				}
			} // for (int k = 4; k < 5; k++)

			if (bFound)
				break;
		}
	} // for (int i = 0; i < iMax; i++)
}

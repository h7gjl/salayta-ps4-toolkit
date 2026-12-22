# SALAYTA PS4 TOOLKIT

واجهة تشخيص وإدارة ملفات مخصصة لأجهزة PS4، تعمل من متصفح الجهاز أو من هاتف على الشبكة المحلية عند تشغيل خادم محلي متوافق.

## الحالة الحالية
- [x] واجهة عربية/إنجليزية متجاوبة.
- [x] تشخيص إرشادي يدوي حسب العَرَض.
- [x] لوحة اتصال بخدمة محلية عبر `GET /api/status`.
- [x] لوحة تشخيص مباشر عبر `GET /api/diagnostics`.
- [x] واجهة فحص ملفات محدودة النطاق عبر `POST /api/storage/scan`.
- [x] تدفق تأكيد حذف لكل عنصر، ولا يظهر الزر إلا إذا أعادت الخدمة `canDelete: true` ومعرّفاً مبهماً.
- [ ] وكيل PS4 محلي فعلي ينفذ واجهات API.
- [ ] ربط FTP للقراءة والفحص على الجهاز.
- [ ] اختبار توافق فعلي على PS4 Pro / FW 12.52 / GoldHEN 2.4b18.14.
- [ ] الحذف الآمن؛ يظل معطلاً حتى اكتمال التحقق الأمني.

## لماذا رابط GitHub Pages لا يفحص الجهاز؟
GitHub Pages يستضيف ملفات الواجهة فقط. لا يستطيع تشغيل payload على جهازك أو قراءة نظام ملفات PS4. يوفر GoldHEN FTP على المنفذ 2121 وBinLoader على 9090، لكن BinLoader ليس واجهة HTTP/JSON ولا يستطيع المتصفح استخدام FTP الخام مباشرة.

يلزم تشغيل خادم ويب محلي على PS4 وتقديم الواجهة وواجهات API من نفس العنوان. لا تضع عنوان IP أو بيانات FTP أو أوامر نظام في JavaScript العام.

## تشغيل الواجهة محلياً
يمكن الاستفادة من [PS4-Websrv 1.5.1](https://github.com/ArabPixel/ps4-websrv/releases/tag/1.5.1) كقاعدة لاستضافة الملفات من `/data/websrv` على المنفذ 80. ملاحظات الإصدار تقول إنه مبني لدعم إصدارات حتى 14.00، وهذا يشمل 12.52 من ناحية رقم النظام. لكن المشروع الأصلي المنشور يتعامل مع GET والملفات الثابتة فقط؛ لا يحتوي على واجهات Toolkit ولا يدعم POST المطلوب لفحص الملفات والحذف. لكن المشروع الأصلي المنشور يتعامل مع GET والملفات الثابتة فقط؛ لا يحتوي على واجهات Toolkit ولا يدعم POST المطلوب لفحص الملفات والحذف. لذلك مجرد تشغيله لا يعني أن Toolkit متصل بالجهاز.

راجع [LOCAL_AGENT_IMPLEMENTATION.md](LOCAL_AGENT_IMPLEMENTATION.md) و[AGENT_API.md](AGENT_API.md) قبل بناء الوكيل.

## واجهات الوكيل المطلوبة
| Method | Path | الوظيفة |
|---|---|---|
| GET | `/api/status` | حالة الوكيل ومعلومات الجهاز المؤكدة |
| GET | `/api/diagnostics` | نتائج الفحوصات المتاحة فعلياً |
| POST | `/api/storage/scan` | فحص نطاق مسموح به للقراءة فقط |
| POST | `/api/storage/delete` | حذف محدود بعد تحقق مستقل؛ معطل افتراضياً |

القيم غير المتاحة يجب أن ترجع `unknown` أو تحذف من الاستجابة. ممنوع اختلاق حرارة أو إصدار Firmware أو مساحة تخزين.

## السلامة
- الفحص للقراءة فقط في الإصدار الأول.
- لا حذف لقواعد البيانات أو ملفات النظام أو الحفظ أو التراخيص أو الحسابات أو ملفات اللعبة الأساسية.
- لا تنفيذ أوامر Shell أو أوامر FTP عامة من المتصفح.
- لا فتح الخادم للإنترنت؛ الشبكة المحلية فقط.
- أي حذف مستقبلي يستخدم ID مبهماً من فحص حديث، لا مساراً يرسله المتصفح.
- لا تعرض بيانات تجريبية على أنها بيانات جهاز حقيقية.

## رابط الواجهة المستضافة
https://h7gjl.github.io/salayta-ps4-toolkit/

هذا الرابط يعرض الواجهة فقط إلى أن يتم بناء الوكيل المحلي وتشغيله على PS4.

## Native PS4 application (PKG)

The project now has a native SDL2 application shell under `src/main.cpp`, an OpenOrbis `Makefile`, and a GitHub Actions workflow at `.github/workflows/build-pkg.yml`. Pushes to native-app paths trigger a cloud build and upload the PKG and EBOOT as workflow artifacts.

Current native build is an **early UI shell**:
- Native PS4 window and controller navigation.
- Overview, diagnostics, storage, add-on and settings screens.
- Explicitly marks live system and file APIs as pending; it does not fabricate results.
- No filesystem deletion or write operations.

A successful CI build proves packaging, not runtime compatibility. The PKG must still be installed and tested on the target PS4 Pro / firmware 12.52 / GoldHEN 2.4b18.14. The native diagnostics, FTP read-only scanner and storage APIs remain future implementation work.

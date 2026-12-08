# Mali GPU Tester

এই ছোট Android অ্যাপটি Android-এর নিজস্ব Vulkan Loader ব্যবহার করে GPU শনাক্ত করে।
এটি Termux-এর Mesa llvmpipe ICD ব্যবহার করে না।

## Build (phone-only workflow)

1. এই ZIP extract করুন।
2. GitHub-এ একটি নতুন empty repository তৈরি করুন, যেমন `mali-gpu-tester`।
3. ZIP-এর ভেতরের ফাইল/ফোল্ডারগুলো repository-র root-এ upload করুন (ZIP ফাইলটি নয়)।
4. `Actions` tab খুলুন।
5. `Build Mali GPU Tester APK` workflow নির্বাচন করে `Run workflow` চাপুন।
6. Build শেষ হলে `Mali-GPU-Tester-debug` artifact ডাউনলোড করুন।
7. ZIP artifact extract করে `app-debug.apk` ফোনে ইনস্টল করুন।
8. অ্যাপ খুলে `GPU পরীক্ষা শুরু করুন` চাপুন।

## Expected result

সফল হলে GPU name-এ Mali/Immortalis বা MediaTek-এর GPU model দেখা যেতে পারে এবং device type হবে Integrated GPU।
যদি CPU renderer বা error আসে, screenshot/text পাঠান।

## Important

- এটি শুধু GPU detection test; এখনো AI video enhancement করে না।
- Root access লাগে না।
- কোনো system/vendor file পরিবর্তন করে না।
- Vulkan support বা GPU acceleration সফল হয়েছে—এটি build/run করে ফলাফল দেখার আগে ধরে নেওয়া যাবে না।

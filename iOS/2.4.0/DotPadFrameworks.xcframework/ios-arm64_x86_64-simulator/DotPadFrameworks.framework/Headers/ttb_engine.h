//
//  ttb_engine.h
//  DotPadFrameworks
//
//  이 파일은 2026-09 에 비웠다.
//
//  점역 엔진의 C API 를 손으로 베낀 사본이었고, 실제 API 와 어긋나 있었다.
//
//    선언했던 것                                    실제
//    MultilineBrailleTranslator(in, out, opt)      (in, out, outputSize, opt)
//    void TableBrailleData(..., out, opt)          int (..., out, outputSize, opt)
//
//  출력 버퍼 크기 자리에 옵션 포인터가 들어가고 있었다. 낡은 .a 와 낡은 헤더가
//  짝이던 동안에는 맞아 있었지만, 엔진 산출물을 갱신하는 순간 깨지는 자리였다.
//
//  지금은 프레임워크 안의 Swift·ObjC 가 BrailleEngineLibrary.xcframework 가
//  **함께 싣는** 헤더에서 선언을 받는다(`@_implementationOnly import BrailleEngine`).
//  사본이 없으므로 어긋날 수 없다.
//
//  앱은 이 프레임워크의 Swift API(BrailleData 등)를 쓴다. 두 앱 저장소 어디에서도
//  C 함수를 직접 부르지 않으므로 이 헤더를 다시 채울 이유는 없다. 필요해지면
//  베끼지 말고 엔진 산출물의 헤더를 공개 헤더로 다시 내는 쪽으로 한다.
//
//  파일 자체는 남긴다 — 프레임워크의 공개 헤더 목록에 들어 있어서, 지우려면
//  project.pbxproj 를 함께 고쳐야 한다.
//

//
//  DotPadFrameworks.h
//  DotPadFrameworks
//
//  Created by inseong.cho_mac on 2022/01/17.
//

#import <Foundation/Foundation.h>
#import "DotPadBrailleTypes.h"
// 점역 엔진의 C API 는 여기서 다시 내지 않는다.
//
// Headers/ttb_engine.h 는 엔진 헤더를 손으로 베낀 사본이고 실제 API 와 어긋나
// 있었다 — MultilineBrailleTranslator 를 3인자로, TableBrailleData 를 6인자
// void 로 선언했는데 실제로는 4인자와 7인자 int 다. 그대로 두면 출력 버퍼 크기
// 자리에 옵션 포인터가 들어간다.
//
// 프레임워크 안의 Swift 는 BrailleEngineLibrary.xcframework 가 함께 싣는
// 모듈에서 선언을 받는다. 앱은 이 프레임워크의 Swift API 를 쓰므로 C 선언이
// 공개될 필요가 없다.
//! Project version number for DotPadFrameworks.
FOUNDATION_EXPORT double DotPadFrameworksVersionNumber;

//! Project version string for DotPadFrameworks.
FOUNDATION_EXPORT const unsigned char DotPadFrameworksVersionString[];

// In this header, you should import all the public headers of your framework using statements like #import <DotPadFrameworks/PublicHeader.h>



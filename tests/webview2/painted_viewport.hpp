#pragma once
#include <cstdint>
#include <cstdlib>
#include <stdexcept>

namespace reff::test {
// 从实际共享像素独立解码，不用宿主的匹配函数，也不从共享帧头推断网页画出的代次。
inline std::uint32_t painted_viewport(const std::uint8_t* pixel) {
    if(pixel[3]!=255 || pixel[7]!=255)throw std::runtime_error("missing opaque viewport stamp");
    std::uint32_t result{};
    int phase=-1;
    for(int i=0;i<3;++i){
        const int raw=pixel[2-i], guard=pixel[6-i];
        // 第二像素的每个通道编码低三位和同一个重绘相位，间距为 8。
        const int code=(guard-16+4)/8;
        if(code<0 || code>15 || std::abs(guard-(16+code*8))>2 || (phase>=0 && phase!=(code&1)))
            throw std::runtime_error("invalid viewport check pixel");
        phase=code&1;
        const int low=code>>1;
        const int decoded=((raw-low+4)/8)*8+low;
        if(decoded>255 || std::abs(decoded-raw)>2)throw std::runtime_error("inconsistent viewport pixels");
        result|=std::uint32_t(decoded)<<(8*i);
    }
    return result;
}
}

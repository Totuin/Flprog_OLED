#include "flprogOledAbstractChip.h"

void FlprogOledAbstractChip::pool(bool en)
{
  if (!en)
  {
    return;
  }
  if (_status != FLPROG_READY_STATUS)
  {
    _device.bus = mainBus();
    if (!_num)
    {
      _num = RT_HW_oled.addDevice(&_device);
      if (!_num)
      {
        return;
      }
    }
    busInit();

    if (_bgr != 255)
    {
      _device.setBGR(_bgr);
    }
    if (_invert != 255)
    {
      _device.setInvert(_invert);
    }
    if (_frameFormat != 255)
    {
      _device.setFrameFormat(_frameFormat);
    }
    _device.setPeriodLimit(_periodLimit);
    _device.setScreenSize(_width, _height);
    _device.modeScreen = _mode;
    if (_firstDebugCallback != 0)
    {
      _firstDebugCallback();
    }
    init();
    _device.setRotation(_rotate);
    _device.setContrast(_contrast);
    _device.setOffSetX(_offSetX);
    _device.setOffSetY(_offSetY);
    _device.setMirrorX(_mirrorX);
    _device.setMirrorY(_mirrorY);
    if (_secondDebugCallback != 0)
    {
      _secondDebugCallback();
    }
    _status = FLPROG_READY_STATUS;
  }
}

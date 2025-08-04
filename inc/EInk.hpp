#ifndef _EINK_HPP_
#define _EINK_HPP_

#include <cstddef>
#include <string>
#include <vector>

struct ViewData
{
  std::vector<std::string> message;
  std::string bmpPath;
  unsigned int fontSize = 16;
  unsigned int angle = 90;
  bool invert = false;
  bool clear = false;
};

class EInk
{
  public:
    EInk();
    virtual ~EInk();
    
    void SetViewData(const ViewData& a_viewData);
    int Run();

  private:
    enum Step
    {
      NONE,
      MODULE_INIT,
      SLEEP,
      CLOSED,
    };
    Step m_eStep;
    const std::vector<std::byte> m_vImage;
    ViewData m_viewData;

    void Init();
    void Exit();

    unsigned char* GetImage() const;
    void Draw() const;
    void Refresh() const;
    void InvertColors();
};

#endif

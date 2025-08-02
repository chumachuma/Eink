#ifndef _EINK_HPP_
#define _EINK_HPP_

#include <cstddef>
#include <vector>

class EInk
{
  public:
    EInk();
    virtual ~EInk();
    
    void Run();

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
    unsigned int m_rotation;

    void Init();
    void Exit();

    unsigned char* GetImage() const;
    void Draw() const;
    void Refresh() const;
};

#endif

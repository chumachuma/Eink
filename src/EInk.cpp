#include <EInk.hpp>

extern "C"
{
  #include "DEV_Config.h"
  #include "GUI_Paint.h"
  #include "GUI_BMPfile.h"
  #include "Debug.h"
  #include "EPD_3in52.h"
}

#include <map>
#include <set>

static const std::map<size_t, sFONT*> size_fonts
{
  { 8 , &Font8  },
  { 12, &Font12 },
  { 16, &Font16 },
  { 20, &Font20 },
  { 24, &Font24 },
};

static const std::set<size_t> rotation_angles{0, 90, 180, 270};

static std::size_t constexpr imageSize = ((EPD_3IN52_WIDTH % 8 == 0)? (EPD_3IN52_WIDTH / 8 ): (EPD_3IN52_WIDTH / 8 + 1)) * EPD_3IN52_HEIGHT;

EInk::EInk():
  m_eStep(NONE),
  m_vImage(imageSize, std::byte())
{
  Init();
}

EInk::~EInk()
{
  Exit();
}

void EInk::Init()
{
  Debug("Initialize e-Paper module\rn");
  if( DEV_Module_Init() != 0 )
    return;

  m_eStep = MODULE_INIT;

  Debug("e-Paper Init and Clear\r\n");
  EPD_3IN52_Init();

  
  Debug("Clear the screen..\r\n");
  EPD_3IN52_Clear();

  Debug("Set VCOM and data interval setting\r\n");
  EPD_3IN52_SendCommand(0x50);
  EPD_3IN52_SendData(0x17);

  DEV_Delay_ms(500);

  Debug("Set image data\r\n");
  Paint_NewImage(GetImage(), EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT, 90, WHITE);
  Paint_Clear(WHITE);

  Debug("Select image buffer\r\n");
  Paint_SelectImage(GetImage());
}

void EInk::Exit()
{
  if ( m_eStep == NONE )
    return;

  Debug("Go to Sleep\r\n");
  EPD_3IN52_sleep();
  m_eStep = SLEEP;

  DEV_Delay_ms(2000); //important, at least 2s

  Debug("close 5V, Module enters 0 power consumption\r\n");
  DEV_Module_Exit();
  m_eStep = CLOSED;
}

void EInk::SetViewData(const ViewData& a_viewData)
{
  m_viewData = a_viewData;
}

int EInk::Run()
{
  if ( m_eStep == NONE )
    return -1;

  if ( !m_viewData.bmpPath.empty() )
  {
    Debug("Read image\r\n");
    GUI_ReadBmp(m_viewData.bmpPath.c_str(), 0, 0);
  }

  if ( !rotation_angles.contains(m_viewData.angle) )
    return -1;
  Debug("Set display rotation\r\n");
  Paint_SetRotate(m_viewData.angle);

  Debug("Get font\r\n");
  auto font = size_fonts.find(m_viewData.fontSize);
  if ( font == size_fonts.end() )
    return -1;

  Debug("Write message\r\n");
  const size_t x_left_margin = 0;
  const size_t y_top_margin = 0;
  size_t yOffset = y_top_margin;
  for (const auto& message: m_viewData.message)
  {
    Paint_DrawString_EN(x_left_margin, yOffset, message.c_str(), font->second, WHITE, BLACK);
    size_t linesLength = 1 + message.length() * font->second->Width / Paint.Width;
    yOffset += linesLength * font->second->Height;
  }

  if ( m_viewData.invert )
    InvertColors(); 

  Draw();
  
  if ( m_viewData.clear )
  {
    Debug("Clear\r\n");
    EPD_3IN52_Clear();
  }

  return 0;
}

unsigned char* EInk::GetImage() const
{
  return reinterpret_cast<unsigned char*>( const_cast<std::byte*>(m_vImage.data()) );
}

void EInk::Draw() const
{
  EPD_3IN52_display(GetImage());
  EPD_3IN52_lut_GC();
  EPD_3IN52_refresh();
  DEV_Delay_ms(2000);
}

void EInk::Refresh() const
{
  EPD_3IN52_display(GetImage());
  EPD_3IN52_lut_DU();
  EPD_3IN52_refresh();
  DEV_Delay_ms(2000);
}

void EInk::InvertColors()
{
  auto data = const_cast<std::byte*>(m_vImage.data());
  for (size_t i=0; i<m_vImage.size(); ++i)
    data[i] = ~data[i];
}

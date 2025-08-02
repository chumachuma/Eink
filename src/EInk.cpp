#include <EInk.hpp>

extern "C"
{
  #include "DEV_Config.h"
  #include "GUI_Paint.h"
  #include "GUI_BMPfile.h"
  #include "Debug.h"
  #include "EPD_3in52.h"
}

static std::size_t constexpr imageSize = ((EPD_3IN52_WIDTH % 8 == 0)? (EPD_3IN52_WIDTH / 8 ): (EPD_3IN52_WIDTH / 8 + 1)) * EPD_3IN52_HEIGHT;

EInk::EInk():
  m_eStep(NONE),
  m_vImage(imageSize, std::byte()),
  m_rotation(90)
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
  Paint_NewImage(GetImage(), EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT, m_rotation, WHITE);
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

void EInk::Run()
{
  if ( m_eStep == NONE )
    return;

  
#if o   // GC waveform refresh 
  Paint_SelectImage(GetImage);

  Paint_Clear(WHITE);
  GUI_ReadBmp("./pic/3in52-2.bmp", 0, 0);
  Draw();

#endif

#if 1 
  Paint_Clear(WHITE);

  printf("Drawing:BlackImage\r\n");
  Paint_DrawPoint(10, 80, BLACK, DOT_PIXEL_1X1, DOT_STYLE_DFT);
  Paint_DrawPoint(10, 90, BLACK, DOT_PIXEL_2X2, DOT_STYLE_DFT);
  Paint_DrawPoint(10, 100, BLACK, DOT_PIXEL_3X3, DOT_STYLE_DFT);
  Paint_DrawLine(20, 70, 70, 120, BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
  Paint_DrawLine(70, 70, 20, 120, BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
  Paint_DrawRectangle(20, 70, 70, 120, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
  Paint_DrawRectangle(80, 70, 130, 120, BLACK, DOT_PIXEL_1X1, DRAW_FILL_FULL);
  Paint_DrawCircle(45, 95, 20, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
  Paint_DrawCircle(105, 95, 20, WHITE, DOT_PIXEL_1X1, DRAW_FILL_FULL);
  Paint_DrawLine(85, 95, 125, 95, BLACK, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
  Paint_DrawLine(105, 75, 105, 115, BLACK, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
  Paint_DrawString_EN(10, 0, "waveshare", &Font16, BLACK, WHITE);
  Paint_DrawString_EN(10, 20, "hello world", &Font12, WHITE, BLACK);
  Paint_DrawNum(10, 33, 123456789, &Font12, BLACK, WHITE);
  Paint_DrawNum(10, 50, 987654321, &Font16, WHITE, BLACK);
  printf("EPD_Display\r\n");
  Draw();
#endif
  Debug("Clear\r\n");
  EPD_3IN52_Clear();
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

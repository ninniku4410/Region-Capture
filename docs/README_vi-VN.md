# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture là tiện ích bổ sung miễn phí cho OBS Studio trên Windows. Kéo chuột chọn một vùng màn hình: tiện ích tự nhận diện cửa sổ mục tiêu và bám theo vùng đó khi cửa sổ di chuyển. Khi cửa sổ biến mất, tiện ích không tự chuyển sang ghi toàn bộ màn hình.

**Nhà phát triển đã kiểm tra trên Windows 10 64-bit và OBS Studio 32.0.4. Các phiên bản khác chưa được xác minh. **

## Tính năng

Tự nhận diện cửa sổ, theo dõi chuyển động và xóa lựa chọn. Vùng ghi và ảnh chờ quá lớn được thu nhỏ theo tỷ lệ để vừa khung nền OBS, không phóng to nội dung nhỏ.

## Cài đặt (Windows 64-bit)

Đóng hoàn toàn OBS. Tải `Region_Capture_Manual_v1.0.0.zip` từ Releases, giải nén rồi sao chép thư mục `obs-region-capture` vào `C:\ProgramData\obs-studio\plugins\`. Kiểm tra `bin\64bit\obs-region-capture.dll` và 15 tệp `.ini` trong `data\locale`, sau đó mở lại OBS. Nếu có, cũng có thể dùng bộ cài `Region_Capture_Setup_v1.0.0.exe`.

## Sử dụng

Thêm Region Capture vào Nguồn của OBS, mở Thuộc tính rồi nhấn “Kéo trên màn hình để chọn vùng”. Kéo chọn vùng và xác nhận bằng dấu tích xanh. Hủy bằng Esc, chuột phải hoặc nút Hủy. “Xóa vùng đã chọn” xóa cửa sổ mục tiêu và tọa độ cắt.

## Ảnh chờ

Chọn tệp PNG/JPEG cục bộ. Ảnh xuất hiện trước khi chọn, sau khi xóa lựa chọn hoặc khi cửa sổ mục tiêu đóng. Khi thu nhỏ cửa sổ hay gián đoạn tạm thời, đầu ra trong suốt. Điều chỉnh kích thước và vị trí trong OBS; chúng được lưu riêng với vùng ghi. Xóa cài đặt không xóa tệp.

## Giới hạn

Chưa hỗ trợ ghi một vùng của màn hình nền. Những nguồn Ghi màn hình khác trong OBS vẫn có thể hiện nội dung desktop. Đổi tiêu đề cửa sổ, thu nhỏ cửa sổ và một số trò chơi có thể làm ngừng ghi. Vùng cắt không tự thay đổi tỷ lệ theo kích thước cửa sổ. Hãy thử ghi video cục bộ trước khi phát trực tiếp.

## Giấy phép

Miễn phí và mã nguồn mở, đi kèm mã nguồn tương ứng và văn bản giấy phép GNU GPL phiên bản 2. Đây không phải sản phẩm chính thức hay được OBS Project hoặc XSplit chứng thực. Rất hoan nghênh góp ý về bản dịch.


## Ủng hộ phát triển

Mọi tính năng của Region Capture đều miễn phí dù bạn có đóng góp hay không. Nếu muốn hỗ trợ việc phát triển, hãy xem [các hình thức ủng hộ tự nguyện](../SUPPORT.md). Đóng góp không mở khóa tính năng hay đem lại hỗ trợ ưu tiên.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

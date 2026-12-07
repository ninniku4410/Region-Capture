# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture là tiện ích bổ sung miễn phí cho OBS Studio trên Windows. Kéo chuột chọn một vùng màn hình: tiện ích tự nhận diện cửa sổ mục tiêu và bám theo vùng đó khi cửa sổ di chuyển. Khi cửa sổ biến mất, tiện ích không tự chuyển sang ghi toàn bộ màn hình.

**Nhà phát triển đã kiểm tra trên Windows 10 64-bit và OBS Studio 32.0.4. Các phiên bản khác chưa được xác minh. **

## Tính năng

Tự nhận diện cửa sổ, theo dõi chuyển động và xóa lựa chọn. Vùng ghi và ảnh chờ quá lớn được thu nhỏ theo tỷ lệ để vừa khung nền OBS, không phóng to nội dung nhỏ.

## Cài đặt (Windows 64-bit)

Đóng hoàn toàn OBS. Tải `Region_Capture_Manual_v1.0.0.zip` từ Releases, giải nén rồi sao chép thư mục `obs-region-capture` vào `C:\ProgramData\obs-studio\plugins\`. Kiểm tra `bin\64bit\obs-region-capture.dll` và 15 tệp `.ini` trong `data\locale`, sau đó mở lại OBS. Nếu có, cũng có thể dùng bộ cài `Region_Capture_Setup_v1.0.0.exe`.

**Yêu cầu:** OBS Studio 32 trở lên (64-bit). Các phiên bản OBS cũ hơn không thể tải plugin.

**SmartScreen:** Trình cài đặt và DLL không có chữ ký số nên Windows SmartScreen có thể hiển thị cảnh báo. Chỉ tải từ GitHub Releases chính thức và đối chiếu giá trị SHA256 trong `SHA256SUMS.txt`.

**Gỡ cài đặt:** Bản trình cài đặt: đóng OBS rồi gỡ "Region Capture (OBS Plugin)" trong Cài đặt > Ứng dụng của Windows. Bản ZIP thủ công: đóng OBS rồi xóa thư mục `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Chỉ thư mục Region Capture bị xóa; OBS, các plugin khác và bộ sưu tập cảnh không bị ảnh hưởng.

## Sử dụng

Thêm Region Capture vào Nguồn của OBS, mở Thuộc tính rồi nhấn “Kéo trên màn hình để chọn vùng”. Kéo chọn vùng và xác nhận bằng dấu tích xanh. Hủy bằng Esc, chuột phải hoặc nút Hủy. “Xóa vùng đã chọn” xóa cửa sổ mục tiêu và tọa độ cắt.

## Ảnh chờ

Chọn tệp PNG/JPEG cục bộ. Ảnh xuất hiện trước khi chọn, sau khi xóa lựa chọn, trong lúc cửa sổ mục tiêu bị thu nhỏ hoặc khi cửa sổ đó đóng. Khi gián đoạn tạm thời, đầu ra trong suốt. Điều chỉnh kích thước và vị trí trong OBS; chúng được lưu riêng với vùng ghi. Xóa cài đặt không xóa tệp.

## Giới hạn

Chưa hỗ trợ ghi một vùng của màn hình nền. Những nguồn Ghi màn hình khác trong OBS vẫn có thể hiện nội dung desktop. Đổi tiêu đề cửa sổ, thu nhỏ cửa sổ và một số trò chơi có thể làm ngừng ghi. Vùng cắt không tự thay đổi tỷ lệ theo kích thước cửa sổ. Hãy thử ghi video cục bộ trước khi phát trực tiếp.

- **Sau khi khởi động lại:** Nếu chỉ khởi động lại OBS trong khi cửa sổ mục tiêu vẫn mở, việc ghi hình sẽ tiếp tục. Sau khi khởi động lại ứng dụng mục tiêu hoặc Windows, việc ghi hình không tự khôi phục (ảnh chờ hoặc trong suốt); hãy chọn lại vùng. Không bao giờ hiển thị cửa sổ khác thay thế.
- **Cửa sổ cùng tiêu đề:** OBS tìm cửa sổ theo tiêu đề, lớp và tệp thực thi, không theo mã định danh duy nhất. Nếu có một cửa sổ khác cùng tiêu đề y hệt đang mở, thao tác chọn sẽ bị từ chối hoặc đầu ra giữ trong suốt cho đến khi chỉ còn một cửa sổ. Trong lúc bị ẩn, một cảnh báo kèm hướng dẫn sẽ hiện ở đầu phần thuộc tính của nguồn.
- Không thể chọn cửa sổ ẩn, ví dụ cửa sổ trên màn hình ảo khác.
- **Phương thức ghi:** Nếu trò chơi hoặc cửa sổ khác hiển thị màu đen, hãy chọn **WGC** ở Phương thức ghi trong thuộc tính nguồn. Tự động đã dùng WGC cho trình duyệt (Chrome, Edge, Firefox) và Office. Trên một số phiên bản Windows, khi dùng WGC có thể xuất hiện viền vàng quanh cửa sổ được ghi (hành vi của Windows). Khi dùng lại một nguồn ghi cửa sổ/trò chơi có sẵn, phương thức của nguồn đó sẽ được dùng.
- **Không ghi âm thanh.** Hãy thêm riêng một nguồn âm thanh OBS (ví dụ Ghi âm thanh ứng dụng).
- **Ghi con trỏ** cũng thay đổi cài đặt con trỏ của nguồn ghi trò chơi/cửa sổ có sẵn mà Region Capture dùng lại; thay đổi vẫn còn sau khi xóa Region Capture.
- Không thể chọn vùng nếu hình chữ nhật bao quanh tất cả màn hình vượt quá 40 triệu điểm ảnh.

## Giấy phép

Miễn phí và mã nguồn mở, đi kèm mã nguồn tương ứng và văn bản giấy phép GNU GPL phiên bản 2. Đây không phải sản phẩm chính thức hay được OBS Project chứng thực. Rất hoan nghênh góp ý về bản dịch.

Copyright (C) 2026 ninniku4410. Phát hành theo giấy phép GNU GPL phiên bản 2 hoặc (tùy bạn chọn) bất kỳ phiên bản nào mới hơn, không kèm bất kỳ bảo đảm nào. Mọi gói phát hành đều kèm đầy đủ mã nguồn tương ứng, gồm các tập lệnh build, đóng gói và tập lệnh trình cài đặt (`installer.iss`). Thành phần bên thứ ba chỉ gồm libobs của OBS Studio (GPL-2.0-or-later) và bộ thực thi Microsoft Visual C++; trình cài đặt được tạo bằng Inno Setup.


## Ủng hộ phát triển

Mọi tính năng của Region Capture đều miễn phí dù bạn có đóng góp hay không. Nếu muốn hỗ trợ việc phát triển, hãy xem [các hình thức ủng hộ tự nguyện](../SUPPORT.md). Đóng góp không mở khóa tính năng hay đem lại hỗ trợ ưu tiên.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

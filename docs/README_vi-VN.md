# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture là tiện ích bổ sung miễn phí cho OBS Studio trên Windows. Kéo chuột chọn một vùng màn hình: tiện ích tự nhận diện cửa sổ mục tiêu và bám theo vùng đó khi cửa sổ di chuyển. Khi cửa sổ biến mất, tiện ích không tự chuyển sang ghi toàn bộ màn hình.

**Nhà phát triển đã kiểm tra trên Windows 10 64-bit và OBS Studio 32.0.4. Các phiên bản khác chưa được xác minh. **

## Tính năng

Tự nhận diện cửa sổ, theo dõi chuyển động và xóa lựa chọn. Vùng ghi và ảnh chờ quá lớn được thu nhỏ theo tỷ lệ để vừa khung nền OBS, không phóng to nội dung nhỏ.

## Cài đặt (Windows 64-bit)

Đóng hoàn toàn OBS. Tải `Region_Capture_Manual_v1.0.1.zip` từ Releases, giải nén rồi sao chép thư mục `obs-region-capture` vào `C:\ProgramData\obs-studio\plugins\`. Kiểm tra `bin\64bit\obs-region-capture.dll` và 15 tệp `.ini` trong `data\locale`, sau đó mở lại OBS. Nếu có, cũng có thể dùng bộ cài `Region_Capture_Setup_v1.0.1.exe`.

Khi cập nhật bản tự biên dịch, hãy thay cả DLL và 15 tệp ngôn ngữ trong `obs-region-capture\data\locale\` bằng các tệp từ cùng một gói mã nguồn. Chỉ thay DLL sẽ thiếu bản dịch cho các mục mới. Tập lệnh `Install-Windows.ps1` đi kèm cài đặt cả hai.

**Yêu cầu:** OBS Studio 32 trở lên (64-bit). Các phiên bản OBS cũ hơn không thể tải plugin.

**SmartScreen:** Trình cài đặt và DLL không có chữ ký số nên Windows SmartScreen có thể hiển thị cảnh báo. Chỉ tải từ GitHub Releases chính thức và đối chiếu giá trị SHA256 trong `SHA256SUMS.txt`.

**Gỡ cài đặt:** Bản trình cài đặt: đóng OBS rồi gỡ "Region Capture (OBS Plugin)" trong Cài đặt > Ứng dụng của Windows. Bản ZIP thủ công: đóng OBS rồi xóa thư mục `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Chỉ thư mục Region Capture bị xóa; OBS, các plugin khác và bộ sưu tập cảnh không bị ảnh hưởng.

## Sử dụng

Thêm Region Capture vào Nguồn của OBS và mở Thuộc tính. Nhấn **Kéo trên màn hình để chọn vùng** rồi kéo một hình chữ nhật trên cửa sổ mục tiêu. Kết thúc lựa chọn bằng dấu ✓ xanh hoặc Enter; hủy bằng nút Hủy, ×, chuột phải hoặc Esc.

**Áp dụng vùng ghi ngay lập tức** quyết định thời điểm áp dụng lựa chọn.

- **Tắt (mặc định):** ✓ trở về Thuộc tính. Kiểm tra vùng mới trong bản xem trước ở phía trên rồi nhấn **OK** tại cửa sổ đó để áp dụng. Hủy, Esc hoặc đóng Thuộc tính sẽ bỏ vùng chưa áp dụng.
- **Bật:** ✓ áp dụng ngay và đóng Thuộc tính bằng thao tác OK thông thường của OBS.

Tùy chọn được lưu theo nguồn. Thuộc tính Region Capture dùng nền xám than, tiêu đề và khung xem trước; các nguồn khác giữ giao diện OBS. Trước khi áp dụng, vùng đề xuất chỉ xuất hiện trong Thuộc tính, không xuất hiện trong đầu ra của nguồn. Không có cửa sổ xác nhận riêng.

Khi kiểm tra, tọa độ hiện phía trên bản xem trước; các ô tọa độ số bị ẩn và nút mặc định bị vô hiệu hóa. Kéo lại để thay vùng đề xuất. Phương thức ghi, con trỏ và ảnh chờ vẫn chỉnh được như trước và bản xem trước phản ánh chúng. **Hủy** bỏ đề xuất và khôi phục cài đặt lúc mở Thuộc tính. **Xóa vùng đã chọn** bỏ đề xuất và đặt lại mục tiêu, tọa độ, giữ ảnh chờ. Ngoài lúc kiểm tra, các ô tọa độ có hiệu lực trực tiếp.

## Ảnh chờ

Chọn tệp PNG/JPEG cục bộ. Ảnh xuất hiện trước khi chọn, sau khi xóa lựa chọn, khi cửa sổ gốc bị thu nhỏ hoặc đóng, hoặc khi tiêu đề hay lớp cửa sổ thay đổi (ví dụ khi tách tab trình duyệt). Khi gián đoạn tạm thời, đầu ra trong suốt. Điều chỉnh kích thước và vị trí trong OBS; chúng được lưu riêng với vùng ghi. Xóa cài đặt không xóa tệp.

## Giới hạn

Chưa hỗ trợ ghi một vùng của màn hình nền. Những nguồn Ghi màn hình khác trong OBS vẫn có thể hiện nội dung desktop. Đổi tiêu đề cửa sổ, thu nhỏ cửa sổ và một số trò chơi có thể làm ngừng ghi. Vùng cắt không tự thay đổi tỷ lệ theo kích thước cửa sổ. Hãy thử ghi video cục bộ trước khi phát trực tiếp.

- **Sau khi khởi động lại:** Nếu chỉ khởi động lại OBS trong khi cửa sổ mục tiêu vẫn mở, việc ghi hình sẽ tiếp tục. Sau khi khởi động lại ứng dụng mục tiêu hoặc Windows, việc ghi hình không tự khôi phục (ảnh chờ hoặc trong suốt); hãy chọn lại vùng. Không bao giờ hiển thị cửa sổ khác thay thế.
- **Cửa sổ cùng tiêu đề:** OBS tìm cửa sổ theo tiêu đề, lớp và tệp thực thi, không theo mã định danh duy nhất. Nếu có một cửa sổ khác cùng tiêu đề y hệt đang mở, thao tác chọn sẽ bị từ chối hoặc đầu ra giữ trong suốt cho đến khi chỉ còn một cửa sổ. Trong lúc bị ẩn, một cảnh báo kèm hướng dẫn sẽ hiện ở đầu phần thuộc tính của nguồn.
- Không thể chọn cửa sổ ẩn, ví dụ cửa sổ trên màn hình ảo khác.
- **Phương thức ghi:** Tự động ưu tiên WGC nếu OBS cho biết WGC khả dụng; nếu không, chế độ chọn tự động của OBS vẫn được dùng (thường là BitBlt). Màn hình đen không phải lúc nào cũng được phát hiện chính xác là lỗi. Nếu có vấn đề, hãy chọn BitBlt hoặc WGC thủ công. Một số phiên bản Windows có thể hiển thị viền vàng khi dùng WGC. Nguồn ghi cửa sổ/trò chơi có sẵn giữ nguyên thiết lập riêng.
- **Không ghi âm thanh.** Hãy thêm riêng một nguồn âm thanh OBS (ví dụ Ghi âm thanh ứng dụng).
- **Ghi con trỏ** cũng thay đổi cài đặt con trỏ của nguồn ghi trò chơi/cửa sổ có sẵn mà Region Capture dùng lại; thay đổi vẫn còn sau khi xóa Region Capture.
- Không thể chọn vùng nếu hình chữ nhật bao quanh tất cả màn hình vượt quá 40 triệu điểm ảnh.

## Giấy phép

Miễn phí và mã nguồn mở, đi kèm mã nguồn tương ứng và văn bản giấy phép GNU GPL phiên bản 2. Đây không phải sản phẩm chính thức hay được OBS Project chứng thực. Rất hoan nghênh góp ý về bản dịch.

Copyright (C) 2026 ninniku4410. Phát hành theo giấy phép GNU GPL phiên bản 2 hoặc (tùy bạn chọn) bất kỳ phiên bản nào mới hơn, không kèm bất kỳ bảo đảm nào. Mọi gói phát hành đều kèm đầy đủ mã nguồn tương ứng, gồm các tập lệnh build, đóng gói và tập lệnh trình cài đặt (`installer.iss`). Thành phần bên thứ ba chỉ gồm libobs của OBS Studio (GPL-2.0-or-later), Qt 6 đi kèm OBS và bộ thực thi Microsoft Visual C++; trình cài đặt được tạo bằng Inno Setup.


## Ủng hộ phát triển

Mọi tính năng của Region Capture đều miễn phí dù bạn có đóng góp hay không. Nếu muốn hỗ trợ việc phát triển, hãy xem [các hình thức ủng hộ tự nguyện](../SUPPORT.md). Đóng góp không mở khóa tính năng hay đem lại hỗ trợ ưu tiên.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

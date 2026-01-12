
// Hàm lấy hệ số lớp đông dựa trên sĩ số sinh viên
const getClassCoefficient = (studentCount) => {
    if (studentCount < 20) return -0.3;
    if (studentCount <= 29) return -0.2;
    if (studentCount <= 39) return -0.1;
    if (studentCount <= 49) return 0;
    if (studentCount <= 59) return 0.1;
    if (studentCount <= 69) return 0.2;
    if (studentCount <= 79) return 0.3; 
    return 0.3;
};

// Xuất hàm này ra để file test có thể sử dụng
module.exports = getClassCoefficient;

// Thêm/sửa học phần
  if (config.key === 'courseSections') {
      // Kiểm tra tính duy nhất của Mã lớp (Validation Unique)
      if (state.courseSections.some(item => item.sectionCode === data.sectionCode && item.id !== state.currentId)) {
          throw new Error(`Giá trị cho trường 'sectionCode' đã tồn tại.`);
      }
      // Kiểm tra giá trị Sĩ số và Số lớp mở (Validation Range)
      // (Giả lập logic validate ngầm định trong form HTML hoặc logic bổ sung nếu có)
      if (data.studentCount < 0) {
           throw new Error("Sĩ số phải lớn hơn hoặc bằng 0");
     }
     if (data.classCount < 1 || data.classCount > 50) {
          throw new Error("Số lượng lớp mở phải từ 1 đến 50");
     }
 }
 // (Thực hiện addDoc hoặc updateDoc thành công)

 //xóa học phần
  const deleteItem = async (configKey, id) => {
      // Node 1: Kiểm tra ràng buộc khóa ngoại
      if (config.key === 'courseSections' && state.assignments.some(a => a.courseSectionId === id)) {
          // Node 2: Báo lỗi ràng buộc
          throw new Error("Không thể xóa Lớp học phần vì đã có phân công giảng dạy cho lớp này.");
      }
      // Node 3: Thực hiện xóa (Thành công)
      await deleteDoc(doc(db, config.collection, id));
 };